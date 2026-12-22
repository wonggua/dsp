#include "Plot.h"
#include "Glass.h"
#include <QApplication>
#include <QBuffer>
#include <QContextMenuEvent>
#include <QDialog>
#include <QFileDialog>
#include <QLabel>
#include <QPdfWriter>
#include <QSaveFile>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <limits>
#include <iterator>

namespace {
const QColor ink("#202125"),muted("#51565B"),axis("#2B2C2F");
// BRAINHash Fig. 5: circle, square, triangle. Fig. 6 supplies a fourth trace.
const QColor waveBlue("#0023F5"),waveRed("#EB3223");
const QColor palette[]={waveBlue,waveRed,QColor("#377D22"),QColor("#8C6BB6")};
// BRAINHash Fig. 2 screenshot: image, text and stage fills.
const QColor barColors[]={QColor("#4472C4"),QColor("#FFE699"),QColor("#7CCE93")};

QFont figureFont(int pixels){
    QFont f=QApplication::font();
    f.setPixelSize(pixels);
    return f;
}

// Qt 5 can map a glyph back to Inter's case variant or a Source Han radical.
// Only change the ToUnicode text, keeping glyph IDs and PDF offsets intact.
void normalizePdfText(QByteArray& pdf){
    int end=0;
    while(true){
        const int start=pdf.indexOf("beginbfrange\n",end);
        if(start<0)return;
        end=pdf.indexOf("endbfrange",start);
        if(end<0)return;
        for(int i=pdf.indexOf('<',start);i>=0&&i+5<end;i=pdf.indexOf('<',i+1)){
            if(pdf.at(i+5)!='>')continue;
            const ushort code=pdf.mid(i+1,4).toUShort(nullptr,16);
            ushort canonical=code;
            switch(code){
            case 0xE081:canonical='(';break;
            case 0xE082:canonical=')';break;
            case 0xE088:canonical='-';break;
            case 0xE09E:canonical=0x2212;break; // mathematical minus
            case 0x2ED4:canonical=0x95E8;break; // 门
            default:
                if(code>=0x2F00&&code<=0x2FD5)
                    canonical=QString(QChar(code)).normalized(QString::NormalizationForm_KC).at(0).unicode();
            }
            if(canonical!=code)
                pdf.replace(i+1,4,QByteArray::number(canonical,16).rightJustified(4,'0').toUpper());
        }
    }
}

QString axisLabel(QString name){
    // Keep the internal " / " separator for cursor readouts.
    const int split=name.indexOf(" / ");
    if(split>=0)name=name.left(split)+" ("+name.mid(split+3)+")";
    return name;
}

int familyOf(const Curve& c,int i){
    return (c.family<0?i:c.family)%int(std::size(palette));
}
QColor colorOf(const Curve& c,int i){
    switch(c.mark){
    case Mark::Spectrum:return waveBlue;
    case Mark::Guide:return "#65666B";
    case Mark::Locator:return "#765386";
    case Mark::Sample:return waveRed;
    case Mark::Bars:return barColors[i%int(std::size(barColors))];
    case Mark::Cloud:return "#2E5597";
    case Mark::Target:return "#FF0200";
    case Mark::Error:return "#A92F41";
    default:return palette[familyOf(c,i)];
    }
}
QPen stroke(const Curve& c,QColor color){
    const bool guide=c.mark==Mark::Guide||c.mark==Mark::Locator;
    const bool eye=c.mark==Mark::Eye;
    if(eye)color.setAlpha(84);
    const double weight=guide||c.mark==Mark::Lane?1.15:eye?1.05:c.mark==Mark::Spectrum?1.45:1.75;
    QPen pen(color,weight,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin);
    if(c.mark==Mark::Locator)pen.setDashPattern({1,3});
    else if(guide)pen.setDashPattern({4.5,3.5});
    else if(c.dashed)pen.setDashPattern({4,2.7});
    return pen;
}

// Shape identifies the modulation, fill and dash identify the FIR method.
void symbol(QPainter& p,QPointF pos,int family,QColor color,bool open,double r){
    p.save();
    p.translate(pos);
    p.setPen(QPen(open?color:QColor(Qt::white),open?1.45:.85,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
    p.setBrush(open?QColor(Qt::white):color);
    if(family==0)p.drawEllipse(QPointF(),r,r);
    else if(family==1)p.drawRect(QRectF(-r*.90,-r*.90,1.8*r,1.8*r));
    else{
        QPolygonF poly;
        if(family==2)poly<<QPointF(0,-r*1.24)<<QPointF(r*1.15,r*.86)<<QPointF(-r*1.15,r*.86);
        else poly<<QPointF(0,-r*1.25)<<QPointF(r,0)<<QPointF(0,r*1.25)<<QPointF(-r,0);
        p.drawPolygon(poly);
    }
    p.restore();
}
void marker(QPainter& p,QPointF pos,const Curve& c,int i,double radius=3.65){
    const QColor color=colorOf(c,i);
    if(c.mark==Mark::Line){
        symbol(p,pos,familyOf(c,i),color,c.dashed,c.dashed?3.25:4.);
        return;
    }
    p.save();
    if(c.mark==Mark::Target||c.mark==Mark::Error){
        const bool target=c.mark==Mark::Target;
        const double arm=target?4.5:3.55;
        for(double w:{target?4.5:3.4,target?2.4:1.7}){
            p.setPen(QPen(w>3?QColor(Qt::white):color,w,Qt::SolidLine,Qt::RoundCap));
            for(int sign:{1,-1}){
                QPointF d(arm,arm*sign);
                p.drawLine(pos-d,pos+d);
            }
        }
    }else if(c.mark==Mark::Cloud){
        const auto dot=color;
        p.setPen(Qt::NoPen);p.setBrush(dot);
        p.drawEllipse(pos,3.3,3.3);
    }else if(c.mark==Mark::Bars){
        p.fillRect(QRectF(pos.x()-5,pos.y()-4,10,8),color);
    }else{
        p.setPen(QPen(Qt::white,.9));
        p.setBrush(color);
        p.drawEllipse(pos,radius,radius);
    }
    p.restore();
}

double niceStep(double raw){
    double scale=std::pow(10.,std::floor(std::log10(raw)));
    double n=raw/scale;
    return scale*(n<1.5?1:n<3?2:n<7.5?5:10);
}
QString number(double value,double step){
    if(std::abs(value)<step*1e-7)return "0";
    return QString::number(value,'g',6).replace('-',"−");
}
QString logLabel(int e){
    if(!e)return "1";
    const QString digits="⁰¹²³⁴⁵⁶⁷⁸⁹";
    QString s="10⁻";
    for(auto ch:QString::number(-e))s+=digits[ch.digitValue()];
    return s;
}
bool valid(QPointF pt){
    return std::isfinite(pt.x())&&std::isfinite(pt.y());
}

struct Measurement {
    QString label,value,unit;
};
Measurement measurement(const QString& axisName,double value){
    return {axisName.section(" / ",0,0).section("（",0,0),
            QString::number(value,'g',6).replace('-',"−"),axisName.section(" / ",1)};
}

// Snap only to measured samples. Use the screen positions from this paint pass,
// including grouped bar offsets and the separate rows for zero BER observations.
struct Probe {
    QPointF mouse,screen,data;
    int series=-1;
    double best=std::numeric_limits<double>::infinity();

    void consider(int i,Mark mark,QPointF pt,QPointF pos,bool logY,double baseline=0,double halfWidth=0){
        if(mark==Mark::Guide||mark==Mark::Locator||mark==Mark::Target)return;
        const double dx=std::abs(mouse.x()-pos.x()),dy=std::abs(mouse.y()-pos.y());
        double distance=dx*dx+dy*dy;
        if(mark==Mark::Bars||mark==Mark::Stem){
            const double vertical=std::abs(mouse.y()-std::clamp(mouse.y(),std::min(pos.y(),baseline),std::max(pos.y(),baseline)));
            if(dx>halfWidth+3||vertical>7)return;
            distance=dx*dx+vertical*vertical;
        }else if(!logY&&(mark==Mark::Line||mark==Mark::Lane||mark==Mark::Step||mark==Mark::Spectrum)){
            // A vertical cursor follows the closest x sample even above a flat trace.
            if(dx>8)return;
            distance=dx*dx+std::min(1.,dy/500.);
        }else if(distance>14*14)return;
        if((mark==Mark::Sample||mark==Mark::Error)&&distance<=25)distance-=26;
        if(distance<=best){best=distance;series=i;screen=pos;data=pt;}
    }

    void paint(QPainter& p,QRectF bounds,const QRectF& inset,const Curve& c,const QString& x,const QString& y) const{
        p.save();
        const QColor color=colorOf(c,series);
        const bool inDetail=inset.contains(mouse);
        const QRectF guide=inDetail?inset:bounds;
        p.setPen(QPen(QColor(55,60,68,100),1,Qt::DashLine));
        p.drawLine(QPointF(screen.x(),guide.top()),QPointF(screen.x(),guide.bottom()));
        auto halo=color;halo.setAlpha(35);
        p.setPen(Qt::NoPen);p.setBrush(halo);p.drawEllipse(screen,8,8);
        p.setPen(QPen(Qt::white,1.6));p.setBrush(color);p.drawEllipse(screen,4.6,4.6);

        const Measurement rows[]={measurement(x,data.x()),measurement(y,data.y())};
        const QFont label=figureFont(14),value=figureFont(16);
        const QFontMetrics labels(label),values(value);
        const int labelWidth=std::max(labels.horizontalAdvance(rows[0].label),labels.horizontalAdvance(rows[1].label));
        const int units=std::max(labels.horizontalAdvance(rows[0].unit),labels.horizontalAdvance(rows[1].unit));
        // Reserve the normal six significant digits so sliding across zero doesn't resize the bubble.
        const int digits=std::max({values.horizontalAdvance("−0.000000"),values.horizontalAdvance(rows[0].value),
                                   values.horizontalAdvance(rows[1].value)});
        constexpr int pad=14,rowHeight=22;
        const int unitSpace=units?units+5:0;
        const int w=2*pad+std::max(labels.horizontalAdvance(c.name),
                                   labelWidth+14+digits+unitSpace);
        const int h=44+2*rowHeight;
        // Prefer open space beside a constellation or a spectrum inset.
        const double right=p.window().width()-12.;
        const double leftLimit=bounds.left()+4;
        double left=screen.x()+19;
        if(left+w>right)left=screen.x()-19-w;
        const bool beside=bounds.right()+18+w<=right;
        if(beside)left=bounds.right()+18;
        if(!inset.isEmpty()&&inset.left()-leftLimit>w+62&&screen.x()>inset.left()-42)
            left=inset.left()-w-62;
        left=std::clamp(left,leftLimit,std::max(leftLimit,right-w));
        // Follow pointer height instead of jumping between peaks on dense traces.
        double top=mouse.y()-h-17;
        if(top<bounds.top()&&mouse.y()<bounds.center().y())top=mouse.y()+17;
        if(beside||inDetail)top=screen.y()-h*.5;
        top=std::clamp(top,bounds.top()+3,std::max(bounds.top()+3,bounds.bottom()-h-4));
        const QRectF box(std::round(left),std::round(top),w,h);
        drawGlassReadout(p,box);
        p.translate(box.topLeft());
        p.setPen(ink);p.setFont(label);
        p.drawText(QRectF(pad,9,w-2*pad,22),Qt::AlignVCenter|Qt::AlignLeft,c.name);
        for(int i=0;i<2;++i){
            const int topRow=34+rowHeight*i;
            p.setFont(label);p.setPen(QColor("#666971"));
            p.drawText(QRectF(pad,topRow,labelWidth+3,rowHeight),Qt::AlignVCenter|Qt::AlignLeft,rows[i].label);
            if(!rows[i].unit.isEmpty())
                p.drawText(QRectF(w-pad-units,topRow,units+2,rowHeight),Qt::AlignVCenter|Qt::AlignLeft,rows[i].unit);
            p.setFont(value);p.setPen(ink);
            p.drawText(QRectF(w-pad-unitSpace-digits-2,topRow,digits+2,rowHeight),Qt::AlignVCenter|Qt::AlignRight,rows[i].value);
        }
        p.restore();
    }
};

void legendKey(QPainter& p,QPointF centre,const Curve& c,int i,bool logY){
    const auto color=colorOf(c,i);
    switch(c.mark){
    case Mark::Line:case Mark::Lane:case Mark::Guide:case Mark::Locator:case Mark::Step:
    case Mark::Spectrum:case Mark::Eye:
        p.setPen(c.mark==Mark::Eye?QPen(color,1.4):stroke(c,color));
        p.drawLine(centre-QPointF(11,0),centre+QPointF(11,0));
        if(logY)marker(p,centre,c,i);
        break;
    case Mark::Stem:
        p.setPen(QPen(color,1.15));p.drawLine(centre,centre+QPointF(0,6));
        marker(p,centre-QPointF(0,2),c,i,3.2);
        break;
    default:marker(p,centre,c,i);
    }
}

int header(QPainter& p,int width,QString title,const QVector<Curve>& curves,bool logY){
    p.save();
    p.setPen(ink);
    // One trace needs no legend when the caption or the axes already identify it.
    const bool single=curves.size()==1;
    if(single&&curves[0].mark==Mark::Spectrum)title=curves[0].name;
    p.setFont(figureFont(16));
    p.drawText(QRectF(0,0,width,28),Qt::AlignLeft|Qt::AlignVCenter,title);
    int left=title.isEmpty()?0:p.fontMetrics().horizontalAdvance(title)+20;
    const bool compact=!logY&&curves.size()>=6&&width<730;
    const int gap=compact?8:15;
    p.setFont(figureFont(compact?13:14));
    const auto fm=p.fontMetrics();
    if(curves.isEmpty()||(single&&(curves[0].mark==Mark::Spectrum||curves[0].mark==Mark::Bars))){
        p.restore();return title.isEmpty()?12:39;
    }
    // Six curves share three modulation keys and two independent method keys.
    if(logY&&curves.size()==6){
        int x=width;
        for(int j=4;j>=0;--j){
            const bool method=j>=3;
            const int i=method?j-3:2*j;
            const auto& c=curves[i];
            const QString label=c.name.section(" ",method?1:0,method?1:0);
            const int textWidth=fm.horizontalAdvance(label)+3;
            x-=textWidth;
            p.setPen(ink);p.drawText(QRectF(x,0,textWidth,28),Qt::AlignVCenter|Qt::AlignLeft,label);
            x-=method?30:18;
            if(method){
                p.setPen(stroke(c,ink));p.drawLine(QPointF(x,14),QPointF(x+22,14));
                symbol(p,QPointF(x+11,14),0,ink,c.dashed,c.dashed?3.25:4.);
            }else symbol(p,QPointF(x+7,14),familyOf(c,i),colorOf(c,i),false,4.5);
            x-=j==3?26:13;
        }
        p.restore();return 39;
    }
    // Break only between complete entries. Account for mixed Latin and Chinese text.
    int row=0;
    for(int first=0;first<curves.size();){
        int end=first,total=0;
        while(end<curves.size()){
            const int length=32+fm.horizontalAdvance(curves[end].name);
            if(total+length+(end>first?gap:0)>width-left)break;
            total+=length+(end>first?gap:0);++end;
        }
        if(end==first){
            if(left){left=0;++row;continue;}
            ++end;total=width;
        }
        int x=width-total;
        for(int i=first;i<end;++i){
            const auto& c=curves[i];
            legendKey(p,{x+11.,14.+row*22},c,i,logY);
            p.setPen(ink);
            const int room=width-x-29;
            p.drawText(QRectF(x+29,row*22,room,28),Qt::AlignLeft|Qt::AlignVCenter,
                       fm.elidedText(c.name,Qt::ElideRight,room));
            x+=32+gap+fm.horizontalAdvance(c.name);
        }
        ++row;first=end;
    }
    p.restore();
    return 39+22*(row-1);
}
}

Curve series(QString name,const dsp::Signal& values,double dx){
    Curve c{name,{}}; c.points.reserve(int(values.size()));
    for(int i=0;i<int(values.size());++i)c.points.append({dx*i,values[i]});
    return c;
}
Plot::Plot(QWidget* box,QLabel* heading):QWidget(box) {
    if(heading){title=heading->text();heading->hide();}
    for(auto label:box->findChildren<QLabel*>())label->hide();
    box->layout()->setContentsMargins(0,0,0,0);box->layout()->addWidget(this);
    setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    setMinimumSize(510,200);
    setMouseTracking(true);
    setAccessibleDescription("悬停读取数据，双击放大查看，右键保存高清 PNG 或矢量 PDF");
}
void Plot::showData(QVector<Curve> data,QString x,QString y,bool logY,bool square,QString caption){
    detailTitle=caption.isEmpty()?title:caption;
    cursorPos={-1,-1};
    setMinimumHeight(logY?300:200);
    curves=std::move(data);xUnit=x;yUnit=y;logScale=logY;squareAxes=square;update();
}
void Plot::enlarge(){
    if(enlarged||curves.isEmpty())return;
    QDialog dialog(this);
    dialog.setWindowTitle(detailTitle);
    dialog.setWindowFlag(Qt::WindowMaximizeButtonHint);
    QVBoxLayout layout(&dialog);
    Plot detail(&dialog);
    detail.title=detailTitle;detail.enlarged=true;
    detail.setAccessibleDescription("悬停读取数据，右键保存高清 PNG 或矢量 PDF，Esc 返回");
    detail.showData(curves,xUnit,yUnit,logScale,squareAxes);
    dialog.resize(screen()->availableGeometry().size()*0.88);
    dialog.exec();
}
void Plot::mouseMoveEvent(QMouseEvent* event){
    if(curves.isEmpty())return;
    cursorPos=event->localPos();update();
}
void Plot::leaveEvent(QEvent* event){
    cursorPos={-1,-1};update();QWidget::leaveEvent(event);
}
void Plot::mouseDoubleClickEvent(QMouseEvent* event){
    if(event->button()==Qt::LeftButton)enlarge();
}
QImage Plot::exportImage() const{
    constexpr int factor=3;
    constexpr int margin=16;
    QImage output((size()+QSize(2*margin,2*margin))*factor,QImage::Format_RGB32);
    if(output.isNull())return {};
    output.setDotsPerMeterX(11339);output.setDotsPerMeterY(11339);
    output.fill(Qt::white);
    QPainter p(&output);
    p.scale(factor,factor);p.translate(margin,margin);draw(p,size(),detailTitle);
    p.end();
    return output;
}
bool Plot::exportPdf(const QString& path) const{
    // Use a fixed page size independent of the window and its screen DPI.
    QSaveFile file(path);
    if(!file.open(QIODevice::WriteOnly))return false;
    QBuffer output;
    if(!output.open(QIODevice::WriteOnly))return false;
    {
        QPdfWriter pdf(&output);
        pdf.setTitle(detailTitle);
        pdf.setResolution(600);
        const QSize canvas=squareAxes?QSize(520,490):QSize(1100,452);
        const QSize page=canvas+QSize(32,32);
        const double mm=squareAxes?89.:183.;
        pdf.setPageSize(QPageSize(QSizeF(mm,mm*page.height()/page.width()),QPageSize::Millimeter,
                                  QString(),QPageSize::ExactMatch));
        pdf.setPageMargins(QMarginsF(0,0,0,0));
        QPainter p(&pdf);
        if(!p.isActive())return false;
        const double scale=std::min(double(pdf.width())/page.width(),double(pdf.height())/page.height());
        p.scale(scale,scale);p.translate(16,16);
        draw(p,canvas,detailTitle);
        if(!p.end())return false;
    }
    output.close();
    normalizePdfText(output.buffer());
    return file.write(output.data())==output.size()&&file.commit();
}
void Plot::contextMenuEvent(QContextMenuEvent* event){
    if(curves.isEmpty())return;
    QMenu menu(this);
    auto zoom=enlarged?nullptr:menu.addAction("放大查看");
    auto save=menu.addAction("保存高清 PNG（3 倍分辨率）");
    auto pdf=menu.addAction("保存矢量 PDF");
    auto action=menu.exec(event->globalPos());
    if(zoom&&action==zoom){enlarge();return;}
    if(action==pdf){
        QString path=QFileDialog::getSaveFileName(this,"保存矢量图",detailTitle+".pdf","PDF (*.pdf)");
        if(!path.isEmpty()&&!exportPdf(path))
            QMessageBox(QMessageBox::NoIcon,"保存失败","请选择可写入的位置。",QMessageBox::Ok,this).exec();
        return;
    }
    if(action!=save)return;
    QString path=QFileDialog::getSaveFileName(this,"保存图像",detailTitle,"PNG (*.png)");
    if(!path.isEmpty()&&!exportImage().save(path,"PNG"))
        QMessageBox(QMessageBox::NoIcon,"保存失败","请选择可写入的位置。",QMessageBox::Ok,this).exec();
}
void Plot::paintEvent(QPaintEvent*){
    QPainter p(this);
    draw(p,size(),title,cursorPos);
}

namespace {
void horizontalTitle(QPainter& p,QRectF box,const QString& unit){
    const auto label=axisLabel(unit);
    const int pos=label.indexOf("Eb/N₀");
    if(pos<0){p.drawText(box,Qt::AlignCenter,label);return;}
    // Draw the two indices on a common baseline, including in PDF exports.
    p.save();
    const QString pieces[]={label.left(pos)+"E","b","/N","0",label.mid(pos+5)};
    double w=0;
    for(int i=0;i<5;++i)
        w+=QFontMetricsF(figureFont(i%2?12:15)).horizontalAdvance(pieces[i]);
    double x=box.center().x()-w/2.;
    for(int i=0;i<5;++i){
        p.setFont(figureFont(i%2?12:15));
        const double advance=QFontMetricsF(p.font()).horizontalAdvance(pieces[i]);
        p.drawText(QPointF(x,box.center().y()+(i%2?8:5)),pieces[i]);x+=advance;
    }
    p.restore();
}

void drawAxes(QPainter& p,const QRectF& area,double bottom,int rows){
    p.setPen(QPen(axis,1.15,Qt::SolidLine,Qt::FlatCap));
    const double x=area.left();
    if(bottom>area.bottom()){
        // Break the axis before the separate observations of zero errors.
        const double y=area.bottom()+8;
        p.drawLine(area.topLeft(),QPointF(x,y-2.5));
        for(double offset:{-2.,2.})p.drawLine(QPointF(x-3,y+offset+1.5),QPointF(x+3,y+offset-1.5));
        p.drawLine(QPointF(x,y+2.5),QPointF(x,bottom));
    }else{
        const double h=area.height()/rows;
        for(int i=0;i<rows;++i){
            const double start=area.top()+i*h+(i?4:0);
            const double end=area.top()+(i+1)*h-(i+1<rows?4:0);
            p.drawLine(QPointF(x,start),QPointF(x,end));
        }
    }
    p.drawLine(QPointF(x-.5,bottom),QPointF(area.right(),bottom));
}

// Show the original FFT bins at higher horizontal magnification. Only use
// empty space above the high-frequency tail; the main trace is always complete.
QRectF spectrumDetail(const Curve& c,QRectF area,double xmax,double ymax){
    if(area.height()<147||area.width()<430||xmax<800||ymax<=0)return {};
    double peak=0;
    for(const auto& pt:c.points){
        if(pt.x()<=200)peak=std::max(peak,pt.y());
        if(pt.x()>.35*xmax&&pt.y()>.13*ymax)return {};
    }
    if(peak<.65*ymax)return {};
    return QRectF(area.left()+area.width()*.48,area.top()+5,area.width()*.46,area.height()*.51);
}
void drawDetail(QPainter& p,const Curve& c,QRectF r,double ymax,double dy,double unit,const QString& label,Probe& probe){
    p.save();
    auto sx=[&](double x){return r.left()+r.width()*x/200.;};
    auto sy=[&](double y){return r.bottom()-r.height()*y/ymax;};
    p.setPen(QPen(axis,.95));
    p.drawLine(r.topLeft(),r.bottomLeft());p.drawLine(r.bottomLeft(),r.bottomRight());
    p.setFont(figureFont(13));
    for(int x=0;x<=200;x+=50){
        p.drawLine(QPointF(sx(x),r.bottom()),QPointF(sx(x),r.bottom()+4));
        p.drawText(QRectF(sx(x)-20,r.bottom()+5,40,17),Qt::AlignCenter,QString::number(x));
    }
    const double step=dy*std::max(1.,std::ceil(23*ymax/(dy*r.height())));
    for(int i=0;i*step<=ymax;i++){
        const double y=sy(i*step);
        p.drawLine(QPointF(r.left()-4,y),QPointF(r.left(),y));
        p.drawText(QRectF(r.left()-54,y-10,47,20),Qt::AlignRight|Qt::AlignVCenter,number(i*step/unit,step/unit));
    }
    p.drawText(QRectF(r.left(),r.bottom()+23,r.width(),20),Qt::AlignCenter,"频率 (Hz)");
    p.translate(r.left()-48,r.center().y());p.rotate(-90);
    p.drawText(QRectF(-45,-10,90,20),Qt::AlignCenter,label);
    p.restore();

    p.save();p.setClipRect(r.adjusted(-1,-1,0,1));
    QPainterPath path;
    for(auto pt:c.points){
        const QPointF at(sx(pt.x()),sy(pt.y()));
        if(path.elementCount()==0)path.moveTo(at);
        else path.lineTo(at);
        if(pt.x()>200)break;
        if(r.contains(probe.mouse))probe.consider(0,c.mark,pt,at,false);
    }
    p.strokePath(path,QPen(waveBlue,1.5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
    p.restore();
}
}

void Plot::draw(QPainter& p,QSize canvas,const QString& caption,QPointF cursor) const{
    const QRect page(QPoint(0,0),canvas);
    // The main plot shares the window's glass. Exports and the detail dialog
    // still get a white paper surface.
    if(p.device()!=this||enlarged)p.fillRect(page,Qt::white);
    p.setRenderHints(QPainter::Antialiasing|QPainter::TextAntialiasing);
    p.setFont(figureFont(15));
    const int top=header(p,canvas.width(),caption,curves,logScale);
    double xmin=std::numeric_limits<double>::infinity(),xmax=-xmin,ymin=xmin,ymax=xmax;
    QVector<int> zeroRow(curves.size(),-1);
    int zeroCount=0;
    for(int i=0;i<curves.size();++i)for(auto pt:curves[i].points){
        if(!valid(pt))continue;
        xmin=std::min(xmin,pt.x());xmax=std::max(xmax,pt.x());
        if(logScale&&pt.y()<=0){
            if(zeroRow[i]<0)zeroRow[i]=zeroCount++;
            continue;
        }
        const double y=logScale?std::log10(pt.y()):pt.y();
        ymin=std::min(ymin,y);ymax=std::max(ymax,y);
    }
    if(xmin>xmax){
        p.setPen(muted);p.drawText(page,Qt::AlignCenter,emptyMessage);return;
    }
    const Mark kind=curves.first().mark;
    const bool bars=kind==Mark::Bars,stem=kind==Mark::Stem,spectrum=kind==Mark::Spectrum;
    const bool lanes=kind==Mark::Lane,onlyZeros=logScale&&ymin>ymax;
    const double dataMin=xmin,dataMax=xmax;
    if(bars||xmin==xmax){xmin-=0.5;xmax+=0.5;}
    const int zeroBand=zeroCount?18+10*zeroCount:0;
    constexpr int left=74,right=23,foot=54;
    QRectF area(left+.5,top+.5,canvas.width()-left-right-1,canvas.height()-top-foot-zeroBand-1);
    if(area.height()<24||area.width()<40)return;
    double dx=niceStep((xmax-xmin)/std::clamp(int(area.width()/85),3,10));
    if(bars)dx=std::max(1.,niceStep((xmax-xmin)/std::max(1,int(area.width()/34))));
    if(stem||logScale||dataMin==dataMax)dx=std::max(1.,dx);
    if(stem&&dataMin==0&&dataMax>=8)dx=std::ceil(dataMax/8.);
    if(!bars&&!squareAxes&&!logScale&&!stem){
        const double next=std::ceil(xmax/dx)*dx;
        if(next-xmax<0.08*dx)xmax=next;
    }
    if(logScale||stem){
        const double gap=(xmax-xmin)*9./area.width();
        xmin-=gap;xmax+=gap;
    }
    double dy=1;
    if(lanes){
        // Keep a common, symmetric scale for the difference and both mixer outputs.
        ymax=std::max({std::abs(ymin),std::abs(ymax),1e-9})*1.15;
        ymin=-ymax;
        dy=niceStep(ymax*.56);
        if(dy>ymax*.65)dy=niceStep(ymax*.36);
    }else if(squareAxes){
        double bound=std::max({std::abs(xmin),std::abs(xmax),std::abs(ymin),std::abs(ymax),1.0})*1.08;
        xmin=ymin=-bound;xmax=ymax=bound;
        const auto center=area.center();
        const double side=std::min(area.width(),area.height());
        area.setSize(QSizeF(side,side));area.moveCenter(center);
        dx=dy=niceStep(2*bound/std::clamp(int(side/48),2,8));
    }else if(logScale){
        ymin=onlyZeros?-3:std::min(-1.,std::floor(ymin));
        ymax=0;
        dy=std::max(1.,std::ceil(-ymin/std::max(1,int(area.height()/24))));
        ymin-=.075;
    }else{
        if(stem||bars||spectrum){ymin=std::min(ymin,0.);ymax=std::max(ymax,0.);}
        if(ymax-ymin<1e-12){ymax+=.5;ymin-=.5;}
        const double pad=(ymax-ymin)*.075;
        ymin=bars||spectrum?0:ymin-pad;
        ymax+=pad;
        dy=niceStep((ymax-ymin)/std::clamp(int(area.height()/38),2,7));
        if(bars)dy=std::max(1.,dy);
    }
    auto sx=[&](double x){return area.left()+(x-xmin)/(xmax-xmin)*area.width();};
    const int rowCount=lanes?curves.size():1;
    const double rowHeight=area.height()/rowCount;
    auto sy=[&](double y,int row=0){return area.top()+(row+(ymax-y)/(ymax-ymin))*rowHeight;};
    const double bottom=area.bottom()+zeroBand;
    const double zeroMiddle=bottom-4-zeroCount*5;
    // Factor out the exponent on small noise traces. Cursor values stay unscaled.
    const double magnitude=std::max(std::abs(ymin),std::abs(ymax));
    const int exponent=!logScale&&magnitude<.01?int(std::floor(std::log10(magnitude))):0;
    const double unit=std::pow(10.,exponent);
    const auto yText=axisLabel(yUnit)+(exponent?" (×"+logLabel(exponent)+")":QString());
    p.save();
    p.translate(area.left()-left+13,area.center().y());p.rotate(-90);
    p.setPen(ink);
    p.drawText(QRectF(-100,-13,200,26),Qt::AlignCenter,yText);
    p.restore();
    p.setPen(ink);
    horizontalTitle(p,QRectF(area.left(),bottom+27,area.width(),24),xUnit);
    p.setFont(figureFont(14));
    const QPen tick(axis,1.1,Qt::SolidLine,Qt::FlatCap);
    const bool showGrid=!bars&&!squareAxes;
    const QPen grid(QColor("#D9D9D9"),.8);
    auto xLabel=[&](double x){
        const double px=sx(x);
        if(showGrid){
            p.setPen(grid);
            p.drawLine(QPointF(px,area.top()),QPointF(px,area.bottom()));
        }
        p.setPen(tick);p.drawLine(QPointF(px,bottom),QPointF(px,bottom+5));
        p.setPen(ink);
        p.drawText(QRectF(px-32,bottom+6,64,20),Qt::AlignCenter,number(x,dx));
    };
    const int firstTick=int(std::ceil(xmin/dx-1e-8)),lastTick=int(std::floor(xmax/dx+1e-8));
    if(logScale){
        // Anchor the tick sequence to the actual sweep, including odd starting dB values.
        const auto& sweep=curves.first().points;
        const int stride=std::max(1,int(std::ceil((sweep.size()-1)*52./area.width())));
        for(int i=0;i<sweep.size();i+=stride)xLabel(sweep[i].x());
    }else for(int i=firstTick;i<=lastTick;++i)xLabel(i*dx);
    if(stem){
        if(sx(firstTick*dx)-sx(dataMin)>34)xLabel(dataMin);
        if(sx(dataMax)-sx(lastTick*dx)>34)xLabel(dataMax);
    }
    auto yLabel=[&](double py,const QString& label){
        if(showGrid&&py>=area.top()&&py<=area.bottom()){
            p.setPen(grid);
            p.drawLine(QPointF(area.left(),py),QPointF(area.right(),py));
        }
        p.setPen(tick);
        p.drawLine(QPointF(area.left()-5,py),QPointF(area.left(),py));
        p.setPen(ink);
        p.drawText(QRectF(area.left()-55,py-12,46,24),Qt::AlignRight|Qt::AlignVCenter,label);
    };
    if(lanes){
        for(int i=0;i<curves.size();++i){
            const double separation=rowHeight*dy/(2*ymax);
            if(separation>=16||separation<8)yLabel(sy(0,i),"0");
            if(separation>=8){
                yLabel(sy(dy,i),number(dy/unit,dy/unit));
                yLabel(sy(-dy,i),number(-dy/unit,dy/unit));
            }
        }
    }else for(int i=int(std::ceil(ymin/dy-1e-8));i<=std::floor(ymax/dy+1e-8);++i){
        const double y=i*dy;
        yLabel(sy(y),logScale?logLabel(int(y)):number(y/unit,dy/unit));
    }
    if(zeroCount)yLabel(zeroMiddle,"0");
    if(onlyZeros){
        p.setPen(muted);
        p.drawText(area,Qt::AlignCenter,"本次测试的所有测量点均未观察到误码");
    }
    if(squareAxes||stem){
        p.setPen(QPen(QColor("#A7ABB1"),.9));
        p.drawLine(QPointF(area.left(),sy(0)),QPointF(area.right(),sy(0)));
        if(squareAxes)p.drawLine(QPointF(sx(0),area.top()),QPointF(sx(0),area.bottom()));
    }
    drawAxes(p,area,bottom,rowCount);
    const auto bounds=area.adjusted(0,0,0,zeroBand);
    const auto clip=bounds.adjusted(-6,-6,6,6);
    const auto inset=spectrum?spectrumDetail(curves.first(),area,xmax,ymax):QRectF();
    const bool hover=clip.contains(cursor)&&!inset.contains(cursor);
    Probe probe{cursor};
    p.save();p.setClipRect(clip);
    // Draw guides first, measured samples last. No interpolation across missing
    // values, eye trace boundaries or observations of zero errors.
    for(int layer=0;layer<=2;++layer)for(int i=0;i<curves.size();++i){
        const auto& c=curves[i];
        const bool guide=c.mark==Mark::Guide||c.mark==Mark::Locator;
        const bool dots=c.mark==Mark::Sample||c.mark==Mark::Target||c.mark==Mark::Error;
        if(layer!=(guide?0:dots?2:1))continue;
        const QColor color=colorOf(c,i);
        const int row=lanes?i:0;
        const bool probeRow=hover&&(!lanes||std::abs(cursor.y()-sy(0,row))<=rowHeight*.5);
        QPainterPath path;
        QVector<QPointF> points;
        bool start=true;
        for(auto pt:c.points){
            if(!valid(pt)){
                if(c.mark==Mark::Eye){p.strokePath(path,stroke(c,color));path=QPainterPath();}
                start=true;continue;
            }
            if(logScale&&pt.y()<=0){
                points.append({sx(pt.x()),zeroMiddle+10*(zeroRow[i]-(zeroCount-1)*.5)});
                if(hover)probe.consider(i,c.mark,pt,points.last(),true);
                start=true;continue;
            }
            QPointF pos(sx(pt.x()),sy(logScale?std::log10(pt.y()):pt.y(),row));
            if(bars){
                const double group=area.width()/(xmax-xmin)*.72;
                const double w=group/curves.size();
                const double barX=pos.x()+(i+.5)*w-group/2;
                const double half=std::max(.5,w/2-1);
                p.fillRect(QRectF(barX-half,pos.y(),2*half,sy(0)-pos.y()),color);
                if(hover)probe.consider(i,c.mark,pt,{barX,pos.y()},false,sy(0),half);
            }else if(c.mark==Mark::Stem){
                p.setPen(QPen(color,1.2));p.drawLine(QPointF(pos.x(),sy(0)),pos);points.append(pos);
            }else if(dots||c.mark==Mark::Cloud){
                points.append(pos);
            }else{
                if(start)path.moveTo(pos);
                else{
                    if(c.mark==Mark::Step)path.lineTo(pos.x(),path.currentPosition().y());
                    path.lineTo(pos);
                }
                if(logScale)points.append(pos);
            }
            if(probeRow&&!bars)probe.consider(i,c.mark,pt,pos,logScale,sy(0),3);
            start=false;
        }
        p.strokePath(path,stroke(c,color));
        const double radius=c.mark==Mark::Stem?std::min(3.1,area.width()/(xmax-xmin)*.39):
                            c.mark==Mark::Sample&&c.points.size()>32?2.7:3.65;
        for(auto pt:points)marker(p,pt,c,i,radius);
    }
    p.restore();
    if(!inset.isEmpty())drawDetail(p,curves.first(),inset,ymax,dy,unit,yText,probe);
    if(probe.series>=0)probe.paint(p,bounds,inset,curves[probe.series],xUnit,yUnit);
}
