#include "Glass.h"
#include <QAbstractItemView>
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QFontDatabase>
#include <QLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QScreen>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QToolTip>
#include <algorithm>
#include <iterator>

void useNeutralPalette(QApplication& app){
    const QDir fonts(QCoreApplication::applicationDirPath()+"/fonts");
    for(const auto name:{"Inter-Regular.ttf","Inter-Bold.ttf",
                         "SourceHanSansSC-Regular.otf","SourceHanSansSC-Bold.otf"}){
        if(QFontDatabase::addApplicationFont(fonts.filePath(name))<0)
            qWarning("Could not load application font: %s",name);
    }
    // A scrolling rectangle would appear below the field before the centred menu.
    app.setEffectEnabled(Qt::UI_AnimateCombo,false);
    auto palette=app.palette();
    for(auto group:{QPalette::Active,QPalette::Inactive,QPalette::Disabled}){
        for(int r=0;r<QPalette::NColorRoles;++r){
            const auto role=QPalette::ColorRole(r);
            const auto c=palette.color(group,role);
            int level=qGray(c.rgb());
            palette.setColor(group,role,QColor(level,level,level,c.alpha()));
        }
        palette.setColor(group,QPalette::Window,QColor("#ffffff"));
        palette.setColor(group,QPalette::Base,QColor("#ffffff"));
        palette.setColor(group,QPalette::Button,QColor("#f4f4f4"));
        palette.setColor(group,QPalette::Highlight,QColor("#d7d7d7"));
        palette.setColor(group,QPalette::HighlightedText,QColor("#151515"));
        palette.setColor(group,QPalette::ToolTipBase,QColor("#f5f5f5"));
        palette.setColor(group,QPalette::ToolTipText,QColor("#1c1c1c"));
    }
    app.setPalette(palette);
    // In particular, disable Windows RGB subpixel fringes on translucent faces.
    QFont font;
    font.setFamilies({"Inter","Source Han Sans SC","Microsoft YaHei UI","Segoe UI"});
    font.setPixelSize(16);
    font.setBold(true);
    font.setStyleStrategy(QFont::NoSubpixelAntialias);
    font.setHintingPreference(QFont::PreferNoHinting);
    app.setFont(font);
    QToolTip::setFont(font);
}

namespace {
QColor gray(int v,int a=255){return QColor(v,v,v,a);}
void rounded(QPainter& p,QRectF r,qreal radius,QBrush brush){
    p.setBrush(brush);p.setPen(Qt::NoPen);p.drawRoundedRect(r,radius,radius);
}
void shadow(QPainter& p,QRectF rect,qreal radius,int extent,int density){
    // Keep the shadow outside the silhouette so clear faces don't turn grey.
    p.save();
    QPainterPath outside;
    outside.addRect(rect.adjusted(-extent,-extent,extent,extent*1.5));
    outside.addRoundedRect(rect,radius,radius);
    p.setClipPath(outside,Qt::IntersectClip);
    const QRectF shifted=rect.translated(0.,extent*.2);
    for(int i=extent;i>0;--i){
        const double d=double(i-1)/extent;
        rounded(p,shifted.adjusted(-i,-i,i,i),radius+i,gray(54,qRound(density*(1-d)*(1-d))));
    }
    p.restore();
}
QLinearGradient edgeLight(){
    // Opposing highlights follow the curved ends, with a dimmer flank in between.
    QLinearGradient edge(0,0,1,1);
    edge.setCoordinateMode(QGradient::ObjectBoundingMode);
    edge.setColorAt(0,Qt::white);edge.setColorAt(.27,gray(255,215));
    edge.setColorAt(.51,gray(255,62));edge.setColorAt(.80,gray(255,215));
    edge.setColorAt(1,Qt::white);
    return edge;
}
void rim(QPainter& p,const QRectF& r,double radius){
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(gray(74,24),.8));p.drawRoundedRect(r.adjusted(-.8,-.8,.8,.8),radius+.8,radius+.8);
    p.setPen(QPen(edgeLight(),1.4));p.drawRoundedRect(r,radius,radius);
}

// Keep QComboBox's own popup and selection model, including keyboard input,
// type-ahead, dismissal and activation. Only the presentation changes.
class PickerMenu final : public QStyledItemDelegate {
    static constexpr int outer=18,pad=5,gutter=26;
    static constexpr int overhang=12;
    QComboBox* box;
    QWidget* popup;
    QPixmap backdrop;
    QPropertyAnimation fade;

    int itemHeight()const{return std::max(38,box->fontMetrics().height()+12);}
    void placeMenu(){
        const int h=itemHeight(),margin=outer+pad;
        int width=box->width()+2*overhang;
        for(int i=0;i<box->count();++i)
            width=std::max(width,box->fontMetrics().horizontalAdvance(box->itemText(i))+gutter+2*pad+15);
        const auto screen=box->screen()->availableGeometry();
        const int rows=std::min(box->count(),box->maxVisibleItems());
        const QSize size=QSize(width+2*outer,rows*h+2*margin).boundedTo(screen.size());
        // Align the current row with the closed control even when it isn't the first item.
        QPoint pos=box->mapToGlobal({-outer-overhang,(box->height()-h)/2-margin-std::max(0,box->currentIndex())*h});
        pos.setX(std::clamp(pos.x(),screen.left(),screen.right()+1-size.width()));
        pos.setY(std::clamp(pos.y(),screen.top(),screen.bottom()+1-size.height()));
        popup->setGeometry(QRect(pos,size));
        // Sample only the owning window. Diffuse it once, never on mouse movement.
        auto host=box->window();
        const QRect region(host->mapFromGlobal(pos),size);
        QPixmap sample(size);sample.fill(Qt::white);
        QPainter p(&sample);
        const QRect visible=region.intersected(host->rect());
        if(!visible.isEmpty())p.drawPixmap(visible.topLeft()-region.topLeft(),host->grab(visible));
        p.end();
        const auto small=sample.scaled(size/18,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
        backdrop=small.scaled(size/29,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    }
    void paintMenu()const{
        QPainter p(popup);
        p.setRenderHints(QPainter::Antialiasing|QPainter::SmoothPixmapTransform);
        QRectF face=QRectF(popup->rect()).adjusted(outer,outer,-outer,-outer);
        constexpr int radius=19;
        shadow(p,face,radius,15,10);
        p.save();
        QPainterPath clip;clip.addRoundedRect(face,radius,radius);
        p.setClipPath(clip);
        p.drawPixmap(popup->rect(),backdrop);
        p.fillRect(face,gray(255,200));
        p.restore();
        rim(p,face,radius);
    }
    bool eventFilter(QObject* object,QEvent* event)override{
        if(object==popup){
            if(event->type()==QEvent::Show){
                placeMenu();
                if(QApplication::isEffectEnabled(Qt::UI_AnimateMenu)&&!popup->testAttribute(Qt::WA_DontShowOnScreen))
                    fade.start();
            }
            if(event->type()==QEvent::Hide){
                fade.stop();popup->setWindowOpacity(1.);
            }
            if(event->type()==QEvent::Paint){paintMenu();return true;}
            return false;
        }
        return QStyledItemDelegate::eventFilter(object,event);
    }
public:
    explicit PickerMenu(QComboBox* owner):QStyledItemDelegate(owner),box(owner),popup(owner->view()->window()){
        fade.setTargetObject(popup);fade.setPropertyName("windowOpacity");
        fade.setDuration(110);fade.setEasingCurve(QEasingCurve::OutCubic);
        fade.setStartValue(.55);fade.setEndValue(1.);
        auto view=box->view();
        view->setFrameShape(QFrame::NoFrame);
        view->setAutoFillBackground(false);
        view->viewport()->setAutoFillBackground(false);
        view->setMouseTracking(true);
        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        popup->setWindowFlags(popup->windowFlags()|Qt::FramelessWindowHint|Qt::NoDropShadowWindowHint);
        popup->setAttribute(Qt::WA_TranslucentBackground);
        popup->setAutoFillBackground(false);
        if(auto frame=qobject_cast<QFrame*>(popup))frame->setFrameShape(QFrame::NoFrame);
        popup->layout()->setContentsMargins(outer+pad,outer+pad,outer+pad,outer+pad);
        popup->installEventFilter(this);
    }
    QSize sizeHint(const QStyleOptionViewItem&,const QModelIndex& index)const override{
        return {box->fontMetrics().horizontalAdvance(index.data().toString())+gutter+15,itemHeight()};
    }
    void paint(QPainter* p,const QStyleOptionViewItem& opt,const QModelIndex& index)const override{
        const bool enabled=index.flags()&Qt::ItemIsEnabled;
        const bool hot=enabled&&(opt.state&QStyle::State_Selected);
        const bool checked=index.row()==box->currentIndex();
        const QRectF row(opt.rect);
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        if(hot)rounded(*p,row.adjusted(0,1,0,-1),14,QColor("#0673E8"));
        const QColor ink=hot?Qt::white:gray(enabled?28:150);
        if(checked){
            const QPointF mid(row.left()+13.5,row.center().y());
            const QPointF tick[]={mid+QPointF(-4.5,.2),mid+QPointF(-1.3,3.6),mid+QPointF(5,-4.0)};
            p->setPen(QPen(ink,2.,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
            p->drawPolyline(tick,3);
        }
        p->setFont(box->font());p->setPen(ink);
        p->drawText(row.adjusted(gutter,0,-10,0),Qt::AlignVCenter|Qt::AlignLeft,index.data().toString());
        p->restore();
    }
};

enum class Face { Button, Primary };
QColor faceColor(Face face){return gray(face==Face::Primary?253:249);}
void capsule(QPainter& p,QRectF r,Face face,QPoint cursor){
    const double rad=r.height()*.5;
    // A subtle lip defines the edge against an otherwise solid white surface.
    rounded(p,r,rad,faceColor(face));
    if(cursor.x()>=0){
        QRadialGradient light(cursor,r.height()*1.55);
        light.setColorAt(0,gray(255,183));light.setColorAt(1,gray(255,0));
        rounded(p,r,rad,light);
    }
    rim(p,r,rad);
}

// Stretch the two ends together and narrow the bridge only while travelling.
void liquidSelection(QPainter& p,QRectF r,double stretch){
    const double h=r.height(),mid=r.center().x(),top=r.top(),bottom=r.bottom();
    const double dip=stretch*h*.18;
    const double reach=std::min(h,(r.width()-h)*.5);
    QPainterPath shape;
    shape.moveTo(r.left()+h*.5,top);
    shape.lineTo(mid-reach,top);
    shape.cubicTo(mid-12,top,mid-10,top+dip,mid,top+dip);
    shape.cubicTo(mid+10,top+dip,mid+12,top,mid+reach,top);
    shape.arcTo(QRectF(r.right()-h,top,h,h),90,-180);
    shape.lineTo(mid+reach,bottom);
    shape.cubicTo(mid+12,bottom,mid+10,bottom-dip,mid,bottom-dip);
    shape.cubicTo(mid-10,bottom-dip,mid-12,bottom,mid-reach,bottom);
    shape.arcTo(QRectF(r.left(),top,h,h),270,-180);
    shape.closeSubpath();
    p.strokePath(shape.translated(0,.8),QPen(gray(63,36),2.5));
    p.fillPath(shape,faceColor(Face::Primary));
    p.strokePath(shape,QPen(edgeLight(),1.35));
}
void focusRing(QPainter& p,QRectF r){
    p.setPen(QPen(gray(45,150),1.3));p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(r.adjusted(-2,-2,2,2),r.height()/2+2,r.height()/2+2);
}

}

void setupGlassPicker(QComboBox* box){
    box->setFixedHeight(32);
    box->setItemDelegate(new PickerMenu(box));
}

void drawGlassReadout(QPainter& p,const QRectF& rect){
    p.save();
    constexpr int radius=15;
    shadow(p,rect,radius,10,11);
    rounded(p,rect,radius,gray(255,249));
    rim(p,rect,radius);
    p.restore();
}

GlassCanvas::GlassCanvas(QWidget* parent):QWidget(parent){}

void GlassCanvas::paintEvent(QPaintEvent*){
    QPainter p(this);
    // One continuous sheet behind the controls, plots and tables. Replace
    // the previous alpha on a partial repaint so hover events cannot cloud it.
    p.setCompositionMode(QPainter::CompositionMode_Source);
    QLinearGradient frost(0,0,width(),height()*.8);
    frost.setColorAt(0,QColor(218,237,252,118));
    frost.setColorAt(.21,QColor(253,254,255,168));
    frost.setColorAt(.46,QColor(229,243,252,121));
    frost.setColorAt(.79,QColor(253,254,255,161));
    frost.setColorAt(1,QColor(225,241,252,125));
    p.fillRect(rect(),QColor(232,239,245,hasBackdrop?236:255));
    p.setCompositionMode(QPainter::CompositionMode_SourceOver);
    p.fillRect(rect(),frost);
    p.setRenderHint(QPainter::Antialiasing);
    // Feather the extra light behind the graph into the surrounding glass.
    QRadialGradient light(width()*.66,height()*.52,width()*.58);
    light.setColorAt(0,gray(255,105));
    light.setColorAt(.55,gray(255,72));
    light.setColorAt(1,gray(255,0));
    p.fillRect(rect(),light);
    // Erase the outside once so all background layers share one antialiased edge.
    if(!window()->isMaximized()&&!window()->isFullScreen()){
        QPainterPath outside;
        outside.addRect(QRectF(rect()).adjusted(-1,-1,1,1));
        outside.addRoundedRect(QRectF(rect()),cornerRadius,cornerRadius);
        p.setCompositionMode(QPainter::CompositionMode_DestinationOut);
        p.fillPath(outside,Qt::black);
        p.setCompositionMode(QPainter::CompositionMode_SourceOver);
    }
    const auto rail=findChild<QWidget*>("parameterRail",Qt::FindDirectChildrenOnly);
    if(!rail||!rail->isVisible())return;
    const QRectF r=QRectF(rail->geometry()).adjusted(.7,.7,-.7,-.7);
    constexpr int railRadius=cornerRadius;
    shadow(p,r,railRadius,9,4);
    QLinearGradient lens(r.topLeft(),r.bottomRight());
    lens.setColorAt(0,gray(255,126));
    lens.setColorAt(.38,gray(255,62));
    lens.setColorAt(.78,gray(255,90));
    lens.setColorAt(1,gray(255,55));
    rounded(p,r,railRadius,lens);
    // One fine reflection follows the rail without a second inset outline.
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(edgeLight(),1.0));
    p.drawRoundedRect(r,railRadius,railRadius);
}

GlassTabs::GlassTabs(QWidget* parent):QTabBar(parent){
    setMouseTracking(true);
    setUsesScrollButtons(false);
    setElideMode(Qt::ElideRight);
    setFixedHeight(52);
    setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Fixed);
    glide.setDuration(225);
    glide.setEasingCurve(QEasingCurve::InOutCubic);
    connect(&glide,&QVariantAnimation::valueChanged,this,[this](QVariant v){
        position=v.toReal();update();
    });
    connect(this,&QTabBar::currentChanged,this,[this](int index){
        glide.stop();
        if(index<0||!isVisible()||window()->testAttribute(Qt::WA_DontShowOnScreen)){
            position=std::max(0,index);update();return;
        }
        glide.setStartValue(position);glide.setEndValue(double(index));glide.start();
    });
}
QSize GlassTabs::tabSizeHint(int)const{return {108,52};}
QSize GlassTabs::minimumTabSizeHint(int)const{return {94,52};}
void GlassTabs::mouseMoveEvent(QMouseEvent* e){
    QTabBar::mouseMoveEvent(e);
    cursorPoint=e->pos();update();
}
void GlassTabs::leaveEvent(QEvent* e){
    cursorPoint={-1,-1};update();QTabBar::leaveEvent(e);
}
void GlassTabs::paintEvent(QPaintEvent*){
    if(!count())return;
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
    auto outer=QRectF(tabRect(0).united(tabRect(count()-1))).adjusted(4,5,-4,-5);
    shadow(p,outer,21,4,11);
    capsule(p,outer,Face::Button,cursorPoint);
    const int from=std::clamp(int(position),0,count()-1),to=std::min(count()-1,from+1);
    const double t=position-from;
    QRectF selection=tabRect(from);
    selection.moveLeft(selection.left()*(1-t)+tabRect(to).left()*t);
    selection.setWidth(selection.width()*(1-t)+tabRect(to).width()*t);
    const double progress=glide.state()==QAbstractAnimation::Running
        ?glide.easingCurve().valueForProgress(double(glide.currentTime())/glide.duration()):0.;
    const double stretch=4*progress*(1-progress);
    const double spread=9*stretch;
    selection.adjust(8-spread,9,-8+spread,-9);
    liquidSelection(p,selection,stretch);
    if(hasFocus()&&style()->styleHint(QStyle::SH_FocusFrame_AboveWidget,nullptr,this)
       &&testAttribute(Qt::WA_KeyboardFocusChange))focusRing(p,selection);
    p.setFont(font());
    for(int i=0;i<count();++i){
        const QRectF r=tabRect(i);
        auto color=gray(i==currentIndex()?20:tabAt(cursorPoint)==i?30:65);
        p.setPen(color);
        p.drawText(r,Qt::AlignCenter,tabText(i));
    }
}

GlassButton::GlassButton(QWidget* parent):QPushButton(parent){
    setMouseTracking(true);
    setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
}
void GlassButton::setAction(Action value){
    action=value;
    updateGeometry();
    update();
}
QSize GlassButton::sizeHint()const{
    return {fontMetrics().horizontalAdvance(text())+(compact()?30:40),compact()?38:50};
}
QSize GlassButton::minimumSizeHint()const{return sizeHint();}
void GlassButton::mouseMoveEvent(QMouseEvent* e){
    cursorPoint=e->pos();update();QPushButton::mouseMoveEvent(e);
}
void GlassButton::leaveEvent(QEvent* e){
    cursorPoint={-1,-1};update();QPushButton::leaveEvent(e);
}
void GlassButton::paintEvent(QPaintEvent*){
    QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
    const bool primary=action==Action::Run;
    const bool small=compact();
    auto r=small?QRectF(rect()).adjusted(4,4,-4,-4):QRectF(rect()).adjusted(5,6,-5,-6);
    const QPoint light=isEnabled()?cursorPoint:QPoint(-1,-1);
    if(!isEnabled())p.setOpacity(.45);
    if(isDown())r.adjust(1,1,-1,-1);
    if(isEnabled())shadow(p,r,r.height()/2,isDown()?2:small?4:5,primary?18:14);
    capsule(p,r,primary?Face::Primary:Face::Button,light);
    if(hasFocus()&&testAttribute(Qt::WA_KeyboardFocusChange))focusRing(p,r);
    auto color=gray(primary?16:31);
    p.setFont(font());
    p.setPen(color);
    p.drawText(r,Qt::AlignCenter,text());
}
