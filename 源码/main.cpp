#include "ui_MainWindow.h"
#include "Dsp.h"
#include "Plot.h"
#include "TraceDelegate.h"
#include "MonoFields.h"
#include "Experiments.h"
#include <QRegularExpressionValidator>
#include <QApplication>
#include <QFutureWatcher>
#include <QtConcurrent>
#include <QDialogButtonBox>
#include <QDir>
#include <QFormLayout>
#include <QHeaderView>
#include <QKeyEvent>
#include <QMessageBox>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QScreen>
#include <QSettings>
#include <QSaveFile>
#include <QFileDialog>
#include <QTemporaryDir>
#include <QTimer>
#include <QShortcut>
#include <QStyle>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <limits>
#include <memory>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#ifdef Q_CC_MSVC
#pragma comment(lib, "user32.lib")
#endif
#endif

namespace {
using namespace dsp;
QString modName(Mod m){return QStringList{"ASK","FSK","PSK"}[int(m)];}
QString methodName(Method m){return m==Method::Window?"窗函数":"频率采样";}
Bits encode(const QString& id){
    Bits bits;
    for(auto digit:id)for(int shift=3;shift>=0;--shift)bits.push_back((digit.digitValue()>>shift)&1);
    return bits;
}
QString decode(const Bits& bits){
    QString id;
    for(size_t i=0;i<bits.size();i+=4){
        int d=8*bits[i]+4*bits[i+1]+2*bits[i+2]+bits[i+3];
        id+=d<=9?QChar('0'+d):QChar('?');
    }
    return id;
}
int errors(const Bits& sent,const Bits& received){
    int count=0;for(size_t i=0;i<sent.size();++i)count+=sent[i]!=received[i];
    return count;
}
struct Row {Mod mod;Method method;int db,bits,errors;};
using Rows=QVector<Row>;
struct SweepState {std::atomic<bool> stop{false};std::atomic<int> done{0};int total=0;};
Rows sweep(Config cfg,int mode,int first,int last,int step,int count,const std::shared_ptr<SweepState>& state){
    Rows rows;
    for(auto mod:{Mod::Ask,Mod::Fsk,Mod::Psk})for(auto method:{Method::Window,Method::Frequency}){
        if(mode==0&&method!=cfg.method)continue;
        if(mode==1&&mod!=cfg.mod)continue;
        Config active=cfg;active.mod=mod;active.method=method;
        Channel channel(active);
        for(int db=first;db<=last;db+=step){
            std::mt19937 source(521),noise(731);
            int wrong=0;
            for(int start=0;start<count;start+=256){
                if(state->stop)return {};
                Bits bits(std::min(256,count-start));for(auto& b:bits)b=source()&1;
                wrong+=errors(bits,channel.run(bits,db,true,noise,false).bits);
            }
            rows.push_back({mod,method,db,count,wrong});++state->done;
        }
    }
    return rows;
}
class Window:public QMainWindow {
    friend int verify(Window&);
public:
    Ui::MainWindow ui{};
    Window(){
        setWindowFlags(Qt::Window|Qt::CustomizeWindowHint|Qt::FramelessWindowHint);
        setAttribute(Qt::WA_TranslucentBackground);
        ui.setupUi(this);
        auto closeWindow=new QShortcut(QKeySequence(Qt::CTRL|Qt::Key_W),this);
        connect(closeWindow,&QShortcut::activated,this,&QWidget::close);
        for(auto box:findChildren<QComboBox*>())setupGlassPicker(box);
        for(auto spin:findChildren<QAbstractSpinBox*>())spin->setFixedHeight(32);
        ui.pageSelector->setDrawBase(false);
        ui.pageSelector->setExpanding(false);
        for(auto name:{"通信链路","FIR 滤波器","性能对比","扩展实验"})ui.pageSelector->addTab(name);
        ui.testPoint->setItemDelegate(new TraceDelegate(ui.testPoint));
        ui.testPoint->setCurrentRow(7);
        ui.extKind->setCurrentRow(0);
        ui.extKind->setFixedHeight(ui.extKind->count()*ui.extKind->sizeHintForRow(0)+2);
        ui.extKind->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        ui.extKind->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        // Let each experiment determine the height it needs. Otherwise the
        // hidden scan controls add their full height below the experiment list.
        ui.controlPages->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Ignored);
        ui.decisionStrip->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Preferred);
        for(auto grid:{ui.commonGrid,ui.settingsGrid0,ui.settingsGrid1,ui.settingsGrid2,ui.extGrid})
            grid->setColumnMinimumWidth(0,94);
        ui.inspectBits->setAction(GlassButton::Action::Inspect);
        ui.exportResults->setAction(GlassButton::Action::Export);
        for(auto button:actions()){
            button->setAction(GlassButton::Action::Run);
            button->setToolTip(button->text()+" (F5)");
        }
        auto run=new QShortcut(QKeySequence(Qt::Key_F5),this);
        connect(run,&QShortcut::activated,this,[this]{actions()[ui.pageSelector->currentIndex()]->click();});
        auto nextTab=new QShortcut(QKeySequence(Qt::CTRL|Qt::Key_Tab),this);
        connect(nextTab,&QShortcut::activated,this,[this]{
            ui.pageSelector->setCurrentIndex((ui.pageSelector->currentIndex()+1)%ui.pageSelector->count());
        });
        time=new Plot(ui.timePlot,ui.timePlotGroupTitle);
        frequency=new Plot(ui.spectrumPlot,ui.spectrumPlotGroupTitle);
        response=new Plot(ui.responsePlot,ui.responsePlotGroupTitle);
        impulse=new Plot(ui.impulsePlot,ui.impulsePlotGroupTitle);
        ber=new Plot(ui.berPlot,ui.berPlotGroupTitle);
        ext=new Plot(ui.extPlot);
        for(auto plot:{time,frequency})plot->setEmptyMessage("请输入学号后四位");
        for(auto table:{ui.extTable,ui.resultsTable,ui.tapTable}){
            table->setShowGrid(false);
            table->setAlternatingRowColors(true);
            table->verticalHeader()->hide();
            table->verticalHeader()->setDefaultSectionSize(30);
            table->setSelectionBehavior(QAbstractItemView::SelectRows);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);
            table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        }
        ui.tapTable->setColumnCount(2);
        ui.tapTable->setHorizontalHeaderLabels({"n","h[n]"});
        ui.tapTable->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Fixed);
        ui.tapTable->setColumnWidth(0,54);
        ui.extSource->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]{1,128}"),ui.extSource));
        ui.exportResults->setEnabled(false);
        connect(ui.runLink,&QPushButton::clicked,this,[this]{runLink(true);});
        connect(ui.designFilter,&QPushButton::clicked,this,[this]{drawFilter();});
        connect(ui.overlayMethod,&QCheckBox::toggled,this,[this]{drawFilter();});
        connect(ui.inspectBits,&QPushButton::clicked,this,[this]{inspectBits();});
        connect(ui.runSweep,&QPushButton::clicked,this,[this]{startSweep();});
        connect(ui.exportResults,&QPushButton::clicked,this,[this]{saveCsv();});
        connect(ui.samplingSettings,&QPushButton::clicked,this,[this]{advanced();});
        auto select=qOverload<int>(&QComboBox::currentIndexChanged);
        connect(ui.extRun,&QPushButton::clicked,this,[this]{runExtension();});
        connect(ui.extKind,&QListWidget::currentRowChanged,this,[this]{updateControls();});
        connect(ui.pageSelector,&QTabBar::currentChanged,this,[this]{updateControls();});
        connect(ui.extSource,&QLineEdit::textChanged,this,[this]{refreshExtension();});
        connect(ui.extDb,qOverload<double>(&QDoubleSpinBox::valueChanged),this,[this]{refreshExtension();});
        for(auto spin:{ui.extSeed,ui.extDelay})connect(spin,qOverload<int>(&QSpinBox::valueChanged),this,[this]{refreshExtension();});
        for(auto box:{ui.modulation,ui.firMethod,ui.firOrder,ui.windowType})
            connect(box,select,this,[this]{refresh();});
        connect(ui.filterType,select,this,[this]{drawFilter();});
        connect(ui.testPoint,&QListWidget::currentRowChanged,this,[this](int row){if(linkReady&&row>=0)drawStage();});
        connect(ui.comparisonMode,select,this,[this]{clearSweep();updateControls();});
        for(auto spin:{ui.bitCount,ui.ebn0Start,ui.ebn0End,ui.ebn0Step})
            connect(spin,qOverload<int>(&QSpinBox::valueChanged),this,[this]{clearSweep();});
        connect(ui.cleanChannel,&QCheckBox::toggled,this,[this](bool on){ui.snrDb->setEnabled(!on);runLink(false);});
        connect(ui.snrDb,qOverload<double>(&QDoubleSpinBox::valueChanged),this,[this]{runLink(false);});
        connect(ui.studentId,&QLineEdit::textChanged,this,[this]{runLink(false);refreshExtension();});
        connect(&watcher,&QFutureWatcher<Rows>::finished,this,[this]{
            timer.stop();busy=false;
            ui.runSweep->setText("开始对比");
            ui.runSweep->setToolTip("开始对比 (F5)");
            if(state->stop){clearSweep();return;}
            rows=watcher.result();showRows();
        });
        connect(&timer,&QTimer::timeout,this,[this]{
            if(!state->stop)ber->setEmptyMessage(QString("已计算 %1 / %2 个测量点").arg(state->done.load()).arg(state->total));
        });
        refresh();
    }
#ifdef Q_OS_WIN
    void syncTransparency(){
        const QSettings preferences("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                                    QSettings::NativeFormat);
        HIGHCONTRASTW contrast{sizeof(HIGHCONTRASTW)};
        const bool highContrast=SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(contrast),&contrast,0)
                                &&(contrast.dwFlags&HCF_HIGHCONTRASTON);
        const bool enabled=!highContrast&&preferences.value("EnableTransparency",1).toBool();
        ui.centralwidget->setDesktopGlass(enabled);
    }
    void showEvent(QShowEvent* event) override{
        QMainWindow::showEvent(event);
        syncTransparency();
    }
    bool nativeEvent(const QByteArray& type,void* message,long* result) override{
        const auto msg=static_cast<const MSG*>(message);
        if(msg->message==WM_SETTINGCHANGE&&ui.centralwidget&&isVisible())syncTransparency();
        if(msg->message==WM_SYSKEYDOWN&&msg->wParam==VK_F4&&(HIWORD(msg->lParam)&KF_ALTDOWN)){
            PostMessageW(msg->hwnd,WM_CLOSE,0,0);
            *result=0;
            return true;
        }
        if(msg->message!=WM_NCHITTEST||!ui.toolbar)
            return QMainWindow::nativeEvent(type,message,result);

        const auto screen=MAKEPOINTS(msg->lParam);
        POINT point{screen.x,screen.y};
        ScreenToClient(msg->hwnd,&point);
        const auto scale=devicePixelRatioF();
        const QPoint pos(int(point.x/scale),int(point.y/scale));
        const int dx=qMin(pos.x(),width()-1-pos.x());
        const int dy=qMin(pos.y(),height()-1-pos.y());
        const int grip=qMax(dx,dy)<GlassCanvas::cornerRadius*2/3?GlassCanvas::cornerRadius*2/3:6;
        const int x=pos.x()<grip?0:pos.x()>=width()-grip?2:1;
        const int y=pos.y()<grip?0:pos.y()>=height()-grip?2:1;
        static constexpr int edges[3][3]={{HTTOPLEFT,HTTOP,HTTOPRIGHT},
                                          {HTLEFT,HTCLIENT,HTRIGHT},
                                          {HTBOTTOMLEFT,HTBOTTOM,HTBOTTOMRIGHT}};
        *result=isMaximized()||isFullScreen()?HTCLIENT:edges[y][x];
        if(*result==HTCLIENT&&pos.y()<ui.toolbar->height()){
            const auto hit=childAt(pos);
            if(hit==ui.toolbar||hit==ui.centralwidget||hit==ui.parameterRail)
                *result=HTCAPTION;
        }
        return true;
    }
#endif
    void resizeEvent(QResizeEvent* event) override{
        QMainWindow::resizeEvent(event);
        // Keep all sixteen bits together before hiding the readout on narrow windows.
        const int width=event->size().width();
        ui.bitsCaption->setVisible(width>=1176);
        ui.rxBits->setVisible(width>=1110);
        ui.decisionRow->setSpacing(width>=1110&&width<1200?5:9);
    }
    ~Window(){if(state)state->stop=true;watcher.waitForFinished();}
    bool idle()const{return !busy;}
    bool saveCursorExample(const QDir& dir){
        QMouseEvent move(QEvent::MouseMove,time->rect().center(),Qt::NoButton,Qt::NoButton,Qt::NoModifier);
        QApplication::sendEvent(time,&move);
        const bool saved=grab().save(dir.filePath("光标读数.png"));
        QEvent leave(QEvent::Leave);
        QApplication::sendEvent(time,&leave);
        return saved;
    }
    bool saveExamplePlots(const QDir& dir,const QString& extensionName={})const{
        if(!dir.mkpath("高清图")||!dir.mkpath("矢量图"))return false;
        auto save=[&](Plot* plot,const QString& name){
            return plot->exportImage().save(dir.filePath("高清图/"+name+".png"))
                && plot->exportPdf(dir.filePath("矢量图/"+name+".pdf"));
        };
        switch(ui.pageSelector->currentIndex()){
        case 0:return save(time,"时域波形")&&save(frequency,"幅度谱");
        case 1:return save(response,"幅频响应")&&save(impulse,"单位冲激响应");
        case 2:return save(ber,"误码率曲线");
        default:return save(ext,extensionName);
        }
    }
private:
    int fs=8000;double widthScale=1.;
    Plot *time,*frequency,*response,*impulse,*ber,*ext;
    Result result;bool linkReady=false,busy=false;int selectedBit=-1;
    Rows rows;std::shared_ptr<SweepState> state;QFutureWatcher<Rows> watcher;QTimer timer;
    Config config()const{
        return {Mod(ui.modulation->currentIndex()),Method(ui.firMethod->currentIndex()),ui.firOrder->currentText().toInt(),
                ui.windowType->currentIndex(),fs,widthScale};
    }
    void advanced(){
        QDialog dialog(this);dialog.setWindowTitle("采样率与滤波带宽");
        QFormLayout form(&dialog);QComboBox rate;QDoubleSpinBox width;
        form.setContentsMargins(20,18,20,16);form.setSpacing(12);
        setupGlassPicker(&rate);width.setFixedHeight(32);
        rate.addItems({"8000","6400","4000","2000"});rate.setCurrentText(QString::number(fs));
        width.setRange(0.5,2.0);width.setSingleStep(0.1);width.setValue(widthScale);
        form.addRow("采样频率（Hz）",&rate);form.addRow("滤波带宽倍率",&width);
        QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);form.addRow(&buttons);
        buttons.button(QDialogButtonBox::Ok)->setText("确定");
        buttons.button(QDialogButtonBox::Cancel)->setText("取消");
        connect(&buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
        connect(&buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        if(dialog.exec()==QDialog::Accepted){fs=rate.currentText().toInt();widthScale=width.value();refresh();}
    }
    void refresh(){
        ui.windowType->setEnabled(config().method==Method::Window);
        clearSweep();drawFilter();runLink(false);
        updateControls();
    }
    void refreshExtension(){if(ui.pageSelector->currentIndex()==3)runExtension();}
    std::array<GlassButton*,4> actions()const{
        return {ui.runLink,ui.designFilter,ui.runSweep,ui.extRun};
    }
    void updateControls(){
        ui.controlPages->setMinimumHeight(0);
        const int page=ui.pageSelector->currentIndex();
        const bool active=page==3;
        const auto buttons=actions();
        for(int i=0;i<4;++i)if(i!=page)buttons[i]->hide();
        buttons[page]->show();
        auto k=lab::Kind(ui.extKind->currentRow());
        bool usesChannel=k==lab::Eye;
        bool digital=k==lab::Qam||k==lab::Dpsk;
        bool usesText=k==lab::Huffman;
        ui.extKind->setVisible(active);
        auto field=[](QLabel* label,QWidget* editor,bool visible){
            label->setVisible(visible);editor->setVisible(visible);
        };
        field(ui.studentIdLabel,ui.studentId,page==0||(active&&(usesChannel||digital)));
        field(ui.modulationLabel,ui.modulation,page==0||(page==2&&ui.comparisonMode->currentIndex()==1)||(active&&usesChannel));
        const bool showMethod=page==2?ui.comparisonMode->currentIndex()==0:!active||usesChannel;
        field(ui.firMethodLabel,ui.firMethod,showMethod);
        field(ui.firOrderLabel,ui.firOrder,!active||usesChannel);
        ui.samplingSettings->setVisible(!active||usesChannel||digital);
        ui.extSource->setVisible(usesText);ui.extSourceLabel->setVisible(usesText);
        ui.extDelay->setVisible(usesChannel);ui.extDelayLabel->setVisible(usesChannel);
        ui.extDb->setVisible(k>=lab::Fec);ui.extNoiseLabel->setVisible(k>=lab::Fec);
        ui.extNoiseLabel->setText(usesChannel?"SNR (dB)":"Eb/N₀ (dB)");
        ui.extSeed->setVisible(k>=lab::Fec);ui.extSeedLabel->setVisible(k>=lab::Fec);
        ui.controlPages->setMinimumHeight(ui.controlPages->currentWidget()->layout()->minimumSize().height());
        refreshExtension();
    }
    void runExtension(){
        auto k=lab::Kind(ui.extKind->currentRow());
        auto id=ui.studentId->text();auto source=ui.extSource->text();
        bool usesText=k==lab::Huffman;
        if((usesText&&!ui.extSource->hasAcceptableInput())||(k>=lab::Dpsk&&!usesText&&id.size()!=4)){
            ui.extTitle->setText(usesText?"请输入 1 至 128 位十进制数字。":"请输入四位学号。");
            ui.extTable->clear();ui.extTable->setRowCount(0);ext->showData({},"","");return;
        }
        auto o=lab::run(k,{config(),id,source,ui.extDb->value(),ui.extSeed->value(),ui.extDelay->value()});
        ui.extTitle->setText(o.title);
        ext->showData(o.curves,o.x,o.y,k==lab::Fec,k==lab::Qam,o.title);
        ui.extTable->clear();ui.extTable->setColumnCount(o.headers.size());ui.extTable->setHorizontalHeaderLabels(o.headers);
        ui.extTable->setRowCount(o.rows.size());
        ui.extResultsLayout->setStretch(1,k==lab::Qam?4:3);
        ui.extTable->setMaximumHeight(36+ui.extTable->verticalHeader()->defaultSectionSize()*o.rows.size());
        for(int i=0;i<o.rows.size();++i)for(int j=0;j<o.rows[i].size();++j)
        {
            auto cell=new QTableWidgetItem(o.rows[i][j]);cell->setToolTip(o.rows[i][j]);
            cell->setTextAlignment(Qt::AlignCenter);ui.extTable->setItem(i,j,cell);
        }
    }
    void runLink(bool report){
        selectedBit=-1;
        auto id=ui.studentId->text();
        if(id.size()!=4||!ui.studentId->hasAcceptableInput()){
            linkReady=false;ui.txValue->setText("—");ui.rxValue->setText("—");ui.errorsValue->setText("—");ui.rxBits->clear();
            for(int k=0;k<ui.testPoint->count();++k)ui.testPoint->item(k)->setData(Qt::UserRole,QVariant());
            time->showData({},"","");frequency->showData({},"","");
            if(report)QMessageBox(QMessageBox::NoIcon,"学号输入","请输入学号的后四位数字。",QMessageBox::Ok,this).exec();
            return;
        }
        Bits sent=encode(id);std::mt19937 rng(731);
        result=Channel(config()).run(sent,ui.cleanChannel->isChecked()?std::numeric_limits<double>::infinity():ui.snrDb->value(),false,rng);
        linkReady=true;ui.txValue->setText(id);ui.rxValue->setText(decode(result.bits));
        const int wrong=errors(sent,result.bits);
        ui.errorsValue->setText(QString("%1 / 16").arg(wrong));
        ui.errorsValue->setProperty("wrong",wrong!=0);
        ui.errorsValue->style()->unpolish(ui.errorsValue);
        ui.errorsValue->style()->polish(ui.errorsValue);
        QString received;
        for(size_t i=0;i<sent.size();++i){
            if(i&&i%4==0)received+="&nbsp;";
            const QString b=QString::number(result.bits[i]);
            received+=sent[i]==result.bits[i]?b:"<u>"+b+"</u>";
        }
        ui.rxBits->setText(received);
        for(int k=0;k<ui.testPoint->count();++k)
            ui.testPoint->item(k)->setData(Qt::UserRole,TraceDelegate::preview(result.stages[k],k==0||k==8));
        drawStage();
        ui.samplingSettings->setToolTip(QString("采样 %1 Hz　码率 200 Baud　载波 %2　带宽倍率 %3")
            .arg(fs).arg(config().mod==Mod::Fsk?"900 / 1100 Hz":"1000 Hz").arg(widthScale));
    }
    void inspectBits(){
        if(!linkReady){runLink(true);return;}
        QDialog dialog(this);dialog.setWindowTitle("逐位抽样判决");
        QVBoxLayout layout(&dialog);
        layout.setContentsMargins(18,16,18,14);layout.setSpacing(12);
        QTableWidget table(16,6);table.setHorizontalHeaderLabels({"码元","发送位","抽样值","门限","接收位","判决"});
        table.setShowGrid(false);table.setAlternatingRowColors(true);
        table.verticalHeader()->setDefaultSectionSize(std::max(24,table.fontMetrics().height()+6));
        table.setEditTriggers(QAbstractItemView::NoEditTriggers);
        table.setSelectionBehavior(QAbstractItemView::SelectRows);
        table.setSelectionMode(QAbstractItemView::SingleSelection);table.verticalHeader()->hide();
        auto bits=encode(ui.studentId->text());int firstError=-1;
        for(int i=0;i<16;++i){
            bool wrong=result.bits[i]!=bits[i];if(wrong&&firstError<0)firstError=i;
            QStringList values{QString::number(i+1),QString::number(bits[i]),QString::number(result.sampleValues[i],'f',4),
                QString::number(result.threshold),QString::number(result.bits[i]),wrong?"错误":"正确"};
            for(int j=0;j<values.size();++j){
                auto item=new QTableWidgetItem(values[j]);
                item->setTextAlignment(Qt::AlignCenter);
                if(wrong&&j==5){auto font=table.font();font.setUnderline(true);item->setFont(font);}
                table.setItem(i,j,item);
            }
        }
        table.horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);layout.addWidget(&table);
        table.selectRow(firstError<0?0:firstError);
        QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);layout.addWidget(&buttons);
        buttons.button(QDialogButtonBox::Ok)->setText("定位码元");
        buttons.button(QDialogButtonBox::Cancel)->setText("关闭");
        connect(&buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
        connect(&buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        dialog.resize(620,16*table.verticalHeader()->defaultSectionSize()+152);
        if(dialog.exec()==QDialog::Accepted){selectedBit=table.currentRow();ui.testPoint->setCurrentRow(7);drawStage();}
    }
    void drawStage(){
        int k=ui.testPoint->currentRow();auto& trace=result.stages[k];
        QVector<Curve> lines{series(ui.testPoint->currentItem()->text(),trace,1000./fs)};
        if(k==0||k==8)lines[0].mark=Mark::Step;
        const bool dualBranch=config().mod==Mod::Fsk && (k==6||k==7);
        if(dualBranch){
            lines[0].name="两路差值";
            const auto& branches=k==6?result.fskMixed:result.fskBaseband;
            lines.append(series("900 Hz 支路",branches[0],1000./fs));
            lines.append(series("1100 Hz 支路",branches[1],1000./fs));
            lines[1].family=2;lines[1].dashed=k==7;
            lines[2].family=3;
            if(k==6)for(auto& line:lines)line.mark=Mark::Lane;
        }
        if(k==7||k==8){
            Curve samples{"抽样点",{},Mark::Sample};
            int sps=fs/200;
            for(int i=0;i<16;++i)samples.points.append({1000.*(i*sps+sps/2)/fs,k==7?result.sampleValues[i]:2.*result.bits[i]-1});
            lines.append(samples);
            if(k==7)lines.append({"判决门限",{{0,result.threshold},{1000.*(trace.size()-1)/fs,result.threshold}},Mark::Guide});
            if(k==7&&selectedBit>=0){
                double x=1000.*(selectedBit*sps+sps/2)/fs;
                auto range=std::minmax_element(trace.begin(),trace.end());
                lines.append({QString("码元 %1").arg(selectedBit+1),{{x,*range.first},{x,*range.second}},Mark::Locator});
            }
        }
        time->showData(lines,"时间 / ms","幅度");
        int n;auto mag=spectrum(trace,n);
        auto spectrumLine=series(dualBranch?"两路差值的单边幅度谱":"单边幅度谱",mag,double(fs)/n);
        spectrumLine.mark=Mark::Spectrum;
        frequency->showData({spectrumLine},"频率 / Hz","幅度");
    }
    void drawFilter(){
        auto c=config();bool bp=ui.filterType->currentIndex()==1;
        auto h=design(c,bp);Curve actual{"实际响应",{}},ideal{"设计目标",{},Mark::Guide};
        for(int i=0;i<=512;++i){
            double hz=i*fs/1024.;
            auto db=[](double x){return std::max(-80.,20*std::log10(std::max(x,1e-12)));};
            actual.points.append({hz,db(gain(h,hz,fs))});ideal.points.append({hz,db(target(c,bp,hz))});
        }
        actual.family=int(c.method);
        QVector<Curve> curves{actual,ideal};
        if(ui.overlayMethod->isChecked()){
            Config alt=c;alt.method=c.method==Method::Window?Method::Frequency:Method::Window;
            auto other=design(alt,bp);Curve overlay{methodName(alt.method),{}};
            curves[0].name=methodName(c.method);
            curves[0].dashed=c.method==Method::Frequency;
            overlay.family=int(alt.method);overlay.dashed=alt.method==Method::Frequency;
            for(auto point:actual.points)overlay.points.append({point.x(),std::max(-80.,20*std::log10(std::max(gain(other,point.x(),fs),1e-12)))});
            curves.append(overlay);
        }
        response->showData(curves,"频率 / Hz","增益 / dB");
        ui.tapTable->setAccessibleName("滤波器系数（"+methodName(c.method)+"法）");
        ui.tapTable->setRowCount(int(h.size()));
        for(int n=0;n<int(h.size());++n){
            auto index=new QTableWidgetItem(QString::number(n));
            auto value=new QTableWidgetItem(QString::number(h[n],'f',8));
            index->setTextAlignment(Qt::AlignCenter);
            value->setTextAlignment(Qt::AlignCenter);
            value->setToolTip(QString::number(h[n],'g',16));
            ui.tapTable->setItem(n,0,index);
            ui.tapTable->setItem(n,1,value);
        }
        auto taps=series("h[n]",h,1);
        taps.mark=Mark::Stem;
        impulse->showData({taps},"采样点 n","幅度");
    }
    void clearSweep(){
        if(busy)state->stop=true;
        ber->setEmptyMessage(ui.ebn0Start->value()>ui.ebn0End->value()?"起始值不能大于终止值。":"");
        rows.clear();ui.resultsTable->setRowCount(0);ui.exportResults->setEnabled(false);ber->showData({},"","");
    }
    void startSweep(){
        if(busy){state->stop=true;ber->setEmptyMessage("正在取消计算…");return;}
        int lo=ui.ebn0Start->value(),hi=ui.ebn0End->value(),step=ui.ebn0Step->value(),mode=ui.comparisonMode->currentIndex();
        if(lo>hi){QMessageBox(QMessageBox::NoIcon,"扫描范围","起始值应小于或等于终止值。",QMessageBox::Ok,this).exec();return;}
        clearSweep();state=std::make_shared<SweepState>();state->total=((hi-lo)/step+1)*(mode==0?3:mode==1?2:6);
        busy=true;ui.runSweep->setText("取消计算");ui.runSweep->setToolTip("取消计算 (F5)");
        ber->setEmptyMessage("正在计算误码率…");timer.start(150);
        auto cfg=config();int count=ui.bitCount->value();auto current=state;
        watcher.setFuture(QtConcurrent::run([=]{return sweep(cfg,mode,lo,hi,step,count,current);}));
    }
    void showRows(){
        QVector<Curve> curves;QString last;
        ui.resultsTable->setRowCount(rows.size());
        for(int i=0;i<rows.size();++i){
            auto r=rows[i];double rate=double(r.errors)/r.bits;
            QString key=modName(r.mod)+" "+methodName(r.method);
            if(key!=last){
                curves.append(Curve{key,{},Mark::Line,int(r.mod),r.method==Method::Frequency});
                last=key;
            }
            curves.last().points.append({double(r.db),rate});
            QStringList cells{modName(r.mod),methodName(r.method),QString::number(r.db),QString::number(r.bits),QString::number(r.errors),QString::number(rate,'g',8)};
            for(int col=0;col<cells.size();++col){
                auto cell=new QTableWidgetItem(cells[col]);
                cell->setTextAlignment(Qt::AlignCenter);
                ui.resultsTable->setItem(i,col,cell);
            }
        }
        ber->showData(curves,"Eb/N₀ / dB","BER",true);ui.exportResults->setEnabled(!rows.isEmpty());
    }
    void saveCsv(){
        QString path=QFileDialog::getSaveFileName(this,"导出误码统计","BER.csv","CSV (*.csv)");if(path.isEmpty())return;
        QSaveFile f(path);
        if(f.open(QIODevice::WriteOnly)){
            QByteArray csv="\xEF\xBB\xBF";csv+="调制,FIR方法,EbN0_dB,测试比特数,错误数,误码率,采样率_Hz,阶数,窗函数,带宽倍率\r\n";
            for(auto r:rows)csv+=QString("%1,%2,%3,%4,%5,%6,%7,%8,%9,%10\r\n").arg(modName(r.mod),methodName(r.method)).arg(r.db).arg(r.bits).arg(r.errors).arg(double(r.errors)/r.bits,0,'g',10).arg(fs).arg(config().order).arg(r.method==Method::Window?ui.windowType->currentText():"—").arg(widthScale).toUtf8();
            if(f.write(csv)==csv.size()&&f.commit())return;
        }
        QMessageBox(QMessageBox::NoIcon,"导出失败","无法保存文件，请检查目标路径。",QMessageBox::Ok,this).exec();
    }
};

int verify(Window& w){
    if(w.windowFlags().testFlag(Qt::WindowTitleHint)||w.windowTitle()!="UI")return 46;
    if(!lab::verify())return 16;
    if(w.config().mod!=Mod::Psk || w.config().method!=Method::Window || !w.linkReady)return 30;
    if(w.ui.studentId->text()!="0316" || w.ui.txValue->text()!="0316" || w.ui.rxValue->text()!="0316")return 15;
    int cases=0;
    // Check linear phase, reference gains, and the single-sided FFT amplitude convention.
    for(int fs:{2000,4000,6400,8000})for(int order:{32,33,63,64,127,128})
        for(auto method:{Method::Window,Method::Frequency})for(int win=0;win<4;++win)for(bool bp:{false,true}){
            Config c;c.fs=fs;c.order=order;c.method=method;c.window=win;
            auto h=design(c,bp);
            for(int i=0;i<=order;++i)
                if(!std::isfinite(h[i])||std::abs(h[i]-h[order-i])>1e-9)return 10;
            if(!(fs==2000&&bp&&order%2) && std::abs(gain(h,bp?1000:0,fs)-1)>1e-8)return 11;
        }
    Signal tone(256);for(int n=0;n<256;++n)tone[n]=std::cos(2*pi*16*n/256);
    int size;auto mag=spectrum(tone,size);if(size!=256||std::abs(mag[16]-1)>1e-10)return 12;
    w.ui.cleanChannel->setChecked(true);
    for(int m=0;m<3;++m)for(int f=0;f<2;++f)for(int o=0;o<6;++o){
        w.ui.modulation->setCurrentIndex(m);w.ui.firMethod->setCurrentIndex(f);w.ui.firOrder->setCurrentIndex(o);
        for(auto id:{"0000","9999","3199","0123","5555"}){
            w.ui.studentId->setText(id);
            if(w.ui.rxValue->text()!=id){std::fprintf(stderr,"FAIL m=%d f=%d order=%s id=%s rx=%s\n",m,f,qPrintable(w.ui.firOrder->currentText()),id,qPrintable(w.ui.rxValue->text()));return 1;}
            ++cases;
        }
    }
    for(int k=0;k<9;++k){
        w.ui.testPoint->setCurrentRow(k);
        if(w.ui.testPoint->currentItem()->data(Qt::UserRole).value<QPolygonF>().isEmpty())return 23;
    }
    QTimer::singleShot(0,[]{if(auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget()))dialog->accept();});
    w.ui.inspectBits->click();if(w.ui.testPoint->currentRow()!=7)return 14;
    w.ui.pageSelector->setCurrentIndex(1);w.ui.filterType->setCurrentIndex(1);w.ui.overlayMethod->setChecked(true);w.ui.designFilter->click();
    if(w.ui.tapTable->rowCount()!=w.ui.firOrder->currentText().toInt()+1)return 24;
    w.ui.pageSelector->setCurrentIndex(2);w.ui.bitCount->setValue(512);w.ui.ebn0Start->setValue(-4);w.ui.ebn0End->setValue(8);
    if(w.ui.comparisonMode->currentText()!="全部六种组合")return 31;
    w.ui.ebn0Step->setValue(12);w.ui.runSweep->click();
    while(!w.idle()){QApplication::processEvents();QThread::msleep(2);}
    if(w.ui.resultsTable->rowCount()!=12||!w.ui.exportResults->isEnabled())return 2;
    for(int i=0;i<12;i+=2){
        int low=w.ui.resultsTable->item(i,4)->text().toInt(),high=w.ui.resultsTable->item(i+1,4)->text().toInt();
        if(low<=high)return 3;
    }
    w.ui.bitCount->setValue(10000000);w.ui.runSweep->click();w.ui.runSweep->click();
    while(!w.idle()){QApplication::processEvents();QThread::msleep(2);}
    if(w.ui.resultsTable->rowCount()!=0 || w.ui.exportResults->isEnabled())return 13;
    w.ui.pageSelector->setCurrentIndex(3);
    if(w.ui.extKind->count()!=lab::Eye+1)return 17;
    for(int i=0;i<w.ui.extKind->count();++i){w.ui.extKind->setCurrentRow(i);w.ui.extRun->click();if(!w.ui.extTable->rowCount())return 17;}
    w.ui.pageSelector->setCurrentIndex(2);w.ui.bitCount->setValue(512);
    w.ui.runSweep->click();while(!w.idle()){QApplication::processEvents();QThread::msleep(2);}
    if(w.ui.resultsTable->rowCount()!=12||w.ui.resultsTable->horizontalHeaderItem(2)->text()!="Eb/N₀（dB）")return 18;
    w.setAttribute(Qt::WA_DontShowOnScreen);w.show();
    QApplication::processEvents();
    for(QWidget* control:std::initializer_list<QWidget*>{
            w.ui.pageSelector,w.ui.modulationLabel,w.ui.runLink,w.ui.rxBits,w.ui.testPoint,
            w.ui.extKind,w.ui.resultsTable,w.ui.resultsTable->horizontalHeader()})
        if(!control->font().bold())return 44;
    for(auto* control:w.findChildren<QWidget*>()){
        if(qobject_cast<QLineEdit*>(control)||qobject_cast<QComboBox*>(control)||qobject_cast<QAbstractSpinBox*>(control)){
            control->ensurePolished();
            if(control->font().weight()!=QFont::Normal)return 45;
        }
    }
    auto plot=w.ber;
    auto image=plot->exportImage();
    if(image.isNull()||image.width()<3*plot->width()||image.height()<3*plot->height())return 20;
    // Only the UI uses glass. The paper margin of an exported figure stays white.
    if(image.pixelColor(0,0)!=QColor(Qt::white))return 35;
    QImage surface(w.size(),QImage::Format_ARGB32_Premultiplied);
    surface.fill(Qt::transparent);
    w.render(&surface,QPoint(),QRegion(),QWidget::DrawChildren);
    for(auto point:{w.ui.parameterRail->mapTo(&w,QPoint(10,90)),plot->mapTo(&w,QPoint(4,40))}){
        const auto c=surface.pixelColor(point);
        if(c.alpha()<90||c==QColor(Qt::white)||(w.ui.centralwidget->desktopGlass()&&c.alpha()==255))return 36;
    }
    for(int right:{0,1})for(int bottom:{0,1}){
        int blended=0;
        for(int y=0;y<GlassCanvas::cornerRadius;++y)for(int x=0;x<GlassCanvas::cornerRadius;++x){
            const int alpha=surface.pixelColor(right?surface.width()-1-x:x,bottom?surface.height()-1-y:y).alpha();
            if(x<4&&y<4&&alpha!=0)return 47;
            if(alpha>0&&alpha<220)++blended;
        }
        if(blended<12)return 48;
    }
    bool opened=false;
    QTimer::singleShot(0,[&]{
        if(auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget())){
            opened=dialog->windowTitle()==w.ui.berPlotGroupTitle->text();
            dialog->reject();
        }
    });
    QMouseEvent zoom(QEvent::MouseButtonDblClick,plot->rect().center(),Qt::LeftButton,Qt::LeftButton,Qt::NoModifier);
    QApplication::sendEvent(plot,&zoom);
    if(!opened)return 21;
    w.ui.pageSelector->setCurrentIndex(0);w.ui.testPoint->setCurrentRow(7);
    QApplication::processEvents();
    const auto initial=w.time->grab().toImage();
    const auto png=w.time->exportImage();
    QMouseEvent move(QEvent::MouseMove,w.time->rect().center(),Qt::NoButton,Qt::NoButton,Qt::NoModifier);
    QApplication::sendEvent(w.time,&move);
    if(initial==w.time->grab().toImage()||png!=w.time->exportImage())return 25;
    QEvent leave(QEvent::Leave);
    QApplication::sendEvent(w.time,&leave);
    if(initial!=w.time->grab().toImage())return 26;
    // With proportional digits, an all-zero frame needs the widest bit readout.
    w.ui.studentId->setText("0000");
    for(int width:{1200,1176,1110}){
        w.resize(width,680);
        QApplication::processEvents();
        if(!w.ui.rxBits->isVisible()||w.ui.rxBits->width()<w.ui.rxBits->sizeHint().width())return 33;
    }
    w.resize(1024,680);
    QApplication::processEvents();
    for(int i=0;i<4;++i){
        w.ui.pageSelector->setCurrentIndex(i);
        QApplication::processEvents();
        if(w.ui.controlPages->currentIndex()!=i||w.ui.resultPages->currentIndex()!=i)return 27;
        for(int j=0;j<4;++j)if(w.actions()[j]->isVisible()!=(i==j))return 28;
        for(auto button:{w.ui.inspectBits,w.ui.exportResults}){
            if(!button->isVisible())continue;
            const QRect bounds(button->mapTo(&w,QPoint()),button->size());
            if(!w.rect().contains(bounds)||button->width()<button->sizeHint().width()
               ||button->height()<button->sizeHint().height())return 32;
        }
        if(w.height()>680||w.width()>1024)return 29;
    }
    for(int k=0;k<w.ui.extKind->count();++k){
        w.ui.extKind->setCurrentRow(k);
        QApplication::processEvents();
        if(w.height()>680||w.width()>1024)return 29;
        if(!w.ui.extKind->viewport()->rect().contains(w.ui.extKind->visualItemRect(w.ui.extKind->item(k))))return 31;
    }
    w.ui.pageSelector->setCurrentIndex(0);
    w.ui.modulation->setCurrentIndex(1);
    QApplication::processEvents();
    if(w.width()>1024)return 34;
    w.ui.testPoint->setCurrentRow(6);
    QApplication::processEvents();
    QTemporaryDir tmp;
    if(!tmp.isValid()||!w.time->exportPdf(tmp.filePath("FSK.pdf")))return 38;
    QFile pdf(tmp.filePath("FSK.pdf"));
    if(!pdf.open(QIODevice::ReadOnly)||pdf.read(5)!="%PDF-")return 39;
    // Exercise the longest menu, including the uncommitted highlight and dismissal.
    auto order=w.ui.firOrder;
    auto view=order->view();
    auto popup=view->window();
    popup->setAttribute(Qt::WA_DontShowOnScreen);
    const int initialRow=order->currentIndex();
    order->showPopup();
    QApplication::processEvents();
    if(!popup->isVisible())return 40;
    for(int i=0;i<order->count();++i)
        if(!view->viewport()->rect().contains(view->visualRect(view->model()->index(i,0))))return 41;
    QKeyEvent step(QEvent::KeyPress,initialRow?Qt::Key_Up:Qt::Key_Down,Qt::NoModifier);
    QApplication::sendEvent(view,&step);
    if(view->currentIndex().row()==initialRow||order->currentIndex()!=initialRow)return 42;
    QKeyEvent cancel(QEvent::KeyPress,Qt::Key_Escape,Qt::NoModifier);
    QApplication::sendEvent(view,&cancel);
    if(popup->isVisible()||order->currentIndex()!=initialRow)return 43;
    std::printf("%d noiseless UI round trips; 9 stages; Eb/N0 BER axis; %d extension pages; cursor, PNG/PDF export, regular fields, bold labels, glass background, compact layout and picker checks passed.\n",cases,w.ui.extKind->count());return 0;
}
}
int main(int argc,char** argv){
#ifdef Q_OS_WIN
    // Grayscale glyph coverage keeps text neutral on translucent surfaces.
    if(qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM","windows:fontengine=freetype");
#endif
    QApplication app(argc,argv);
    app.setStyle(new MonoFields);
    useNeutralPalette(app);
    Window w;
    if(app.arguments().contains("--verify"))return verify(w);
    const int examples=app.arguments().indexOf("--examples");
    if(examples>=0 && examples+1<argc){
        QDir dir(app.arguments()[examples+1]);
        if(!dir.mkpath("."))return 4;
        w.setAttribute(Qt::WA_DontShowOnScreen);w.show();
        bool savedDialog=false;
        QTimer::singleShot(100,[&]{
            if(auto dialog=qobject_cast<QDialog*>(app.activeModalWidget())){
                savedDialog=dialog->grab().save(dir.filePath("逐位抽样判决.png"));
                dialog->reject();
            }
        });
        w.ui.inspectBits->click();
        if(!savedDialog)return 8;
        w.ui.testPoint->setCurrentRow(7);
        for(int i=0;i<3;++i){
            w.ui.pageSelector->setCurrentIndex(i);
            if(i==1)w.ui.overlayMethod->setChecked(true);
            if(i==2){
                w.ui.comparisonMode->setCurrentIndex(2);w.ui.runSweep->click();
                while(!w.idle()){app.processEvents();QThread::msleep(5);}
                QSaveFile output(dir.filePath("BER.csv"));
                if(!output.open(QIODevice::WriteOnly))return 5;
                QByteArray data="\xEF\xBB\xBF";data+="调制,FIR方法,EbN0_dB,测试比特数,错误数,误码率\r\n";
                for(int row=0;row<w.ui.resultsTable->rowCount();++row){
                    QStringList fields;
                    for(int col=0;col<6;++col)fields<<w.ui.resultsTable->item(row,col)->text();
                    data+=fields.join(",").toUtf8()+"\r\n";
                }
                if(output.write(data)!=data.size()||!output.commit())return 6;
            }
            app.processEvents();
            if(!w.grab().save(dir.filePath(QStringList{"通信链路.png","FIR滤波器.png","性能对比.png"}[i])))return 7;
            if(!w.saveExamplePlots(dir))return 22;
            if(!i&&!w.saveCursorExample(dir))return 30;
        }
        w.ui.pageSelector->setCurrentIndex(3);
        QStringList files{"码型比较","霍夫曼编码","信道纠错","DPSK","16-QAM","系统眼图"};
        for(int k=0;k<files.size();++k){
            w.ui.extKind->setCurrentRow(k);app.processEvents();
            if(!w.grab().save(dir.filePath(files[k]+".png")))return 19;
            if(!w.saveExamplePlots(dir,files[k]))return 22;
        }
        return 0;
    }
    // Leave space to grab the glass edges on small or scaled displays.
    if(auto screen=w.screen())
        w.resize(w.size().boundedTo(screen->availableGeometry().size()-QSize(16,16)));
    w.show();return app.exec();
}

