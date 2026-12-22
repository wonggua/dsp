#pragma once

#include <QAbstractSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QLineEdit>
#include <QPainter>
#include <QProxyStyle>
#include <QStyleOption>
#include <QVariantAnimation>

// Keep the real Qt editors, popups, focus handling and keyboard navigation.
class MonoFields final : public QProxyStyle {
    static constexpr int arrowWidth=25;
    static constexpr int pickerArrow=33;

    static QColor gray(int v,int a=255){return QColor(v,v,v,a);}

    static void surface(QPainter* p,const QStyleOption* o){
        const bool enabled=o->state & State_Enabled;
        const bool focus=enabled && (o->state & State_HasFocus);
        const bool hover=enabled && (o->state & State_MouseOver);
        const QRectF r=QRectF(o->rect).adjusted(1,1,-1,-1);
        p->setRenderHint(QPainter::Antialiasing);
        p->setBrush(Qt::white);
        p->setPen(QPen(gray(54,focus?150:hover?66:30),focus?1.6:1.));
        p->drawRoundedRect(r,10,10);
        if(enabled&&!focus){
            p->setBrush(Qt::NoBrush);
            p->setPen(QPen(gray(255,200),1));
            p->drawRoundedRect(r.adjusted(.7,.7,-.7,-.7),9.3,9.3);
        }
    }

    static void chevron(QPainter* p,QPointF center,int sign,bool enabled,bool pressed=false){
        const double d=pressed?2.6:3.1;
        const QPointF points[]={center+QPointF(-d,-1.4*sign),
                                center+QPointF(0,1.4*sign),
                                center+QPointF(d,-1.4*sign)};
        p->setPen(QPen(gray(enabled?39:169),1.5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
        p->drawPolyline(points,3);
    }

    static void picker(QPainter* p,const QStyleOptionComboBox* o,QPointF mid){
        const bool enabled=o->state & State_Enabled;
        const bool open=o->state & (State_On|State_Sunken);
        const bool hover=enabled && (o->state & State_MouseOver);
        const bool focus=enabled && (o->state & State_HasFocus) && (o->state & State_KeyboardFocusChange);
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        if(!enabled)p->setOpacity(.45);
        const QRectF face=QRectF(o->rect).adjusted(1.5,1.5,-1.5,-2.5);
        const double radius=face.height()/2;
        p->setPen(Qt::NoPen);
        p->setBrush(gray(0,14));
        p->drawRoundedRect(face.adjusted(-.5,.5,.5,1.8),radius+1,radius+1);
        p->setPen(QPen(focus?QColor("#1673E6"):gray(0,hover?47:27),focus?1.8:1));
        p->setBrush(gray(open?242:hover?250:255));
        p->drawRoundedRect(face,radius,radius);
        mid.setY(face.center().y());
        p->setPen(Qt::NoPen);
        p->setBrush(gray(0,open?28:hover?21:13));
        p->drawEllipse(mid,10.5,10.5);
        p->setPen(QPen(gray(42),1.7,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
        for(int sign:{-1,1}){
            const QPointF pts[]={mid+QPointF(-3.4,sign*1.85),mid+QPointF(0,sign*5.1),
                                 mid+QPointF(3.4,sign*1.85)};
            p->drawPolyline(pts,3);
        }
        p->restore();
    }

    static void toggle(QPainter* p,const QStyleOption* o,const QWidget* w){
        double t=(o->state & State_On)?1.:0.;
        if(auto motion=w->findChild<QVariantAnimation*>("switchSlide"))
            if(motion->state()==QAbstractAnimation::Running)t=motion->currentValue().toDouble();
        const bool down=o->state & State_Sunken;
        const bool hovered=o->state & State_MouseOver;
        const bool focused=(o->state & State_HasFocus) && (o->state & State_KeyboardFocusChange);
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        if(!(o->state & State_Enabled))p->setOpacity(0.45);
        const QRectF track=QRectF(o->rect).adjusted(1,1,-1,-1);
        p->setPen(QPen(gray(0,focused?160:21),focused?1.6:1.));
        p->setBrush(gray(39,qRound(65+174*t)+(hovered?14:0)));
        p->drawRoundedRect(track,track.height()/2,track.height()/2);
        const double h=track.height()-4,width=h+(down?2:0);
        const QRectF thumb(track.left()+2+t*(track.width()-4-width),track.top()+2,width,h);
        p->setPen(Qt::NoPen);
        p->setBrush(gray(0,40));
        p->drawRoundedRect(thumb.translated(0,1),h/2,h/2);
        p->setBrush(Qt::white);
        p->drawRoundedRect(thumb,h/2,h/2);
        p->restore();
    }

public:
    MonoFields():QProxyStyle(QStringLiteral("Fusion")){}
    using QProxyStyle::polish;
    void polish(QWidget* w) override{
        QProxyStyle::polish(w);
        if(qobject_cast<QComboBox*>(w)||qobject_cast<QAbstractSpinBox*>(w)||qobject_cast<QCheckBox*>(w))
            w->setAttribute(Qt::WA_Hover);
        if(auto box=qobject_cast<QCheckBox*>(w)){
            if(box->findChild<QVariantAnimation*>("switchSlide"))return;
            auto motion=new QVariantAnimation(box);
            motion->setObjectName("switchSlide");
            motion->setDuration(155);
            motion->setEasingCurve(QEasingCurve::OutCubic);
            connect(motion,&QVariantAnimation::valueChanged,box,[box]{box->update();});
            connect(box,&QCheckBox::toggled,box,[box,motion](bool on){
                double from=motion->state()==QAbstractAnimation::Running?
                    motion->currentValue().toDouble():(on?0.:1.);
                motion->stop();
                if(!box->isVisible()||box->window()->testAttribute(Qt::WA_DontShowOnScreen))return;
                motion->setStartValue(from);
                motion->setEndValue(on?1.:0.);
                motion->start();
            });
        }
    }

    int styleHint(StyleHint h,const QStyleOption* o=nullptr,const QWidget* w=nullptr,QStyleHintReturn* result=nullptr)const override{
        // The fixed-height picker rows fit in one view without menu scroller buttons.
        if(h==SH_ComboBox_Popup&&qobject_cast<const QComboBox*>(w))return 0;
        return QProxyStyle::styleHint(h,o,w,result);
    }

    int pixelMetric(PixelMetric m,const QStyleOption* o=nullptr,const QWidget* w=nullptr) const override{
        if(qobject_cast<const QCheckBox*>(w)){
            if(m==PM_IndicatorWidth)return 35;
            if(m==PM_IndicatorHeight)return 22;
            if(m==PM_CheckBoxLabelSpacing)return 7;
        }
        return QProxyStyle::pixelMetric(m,o,w);
    }

    void drawPrimitive(PrimitiveElement e,const QStyleOption* o,QPainter* p,const QWidget* w=nullptr) const override{
        if(e==PE_IndicatorCheckBox&&qobject_cast<const QCheckBox*>(w)){
            toggle(p,o,w);
            return;
        }
        if(e==PE_PanelLineEdit&&w&&qobject_cast<QAbstractSpinBox*>(w->parentWidget()))return;
        QProxyStyle::drawPrimitive(e,o,p,w);
    }

    QRect subControlRect(ComplexControl c,const QStyleOptionComplex* o,SubControl sc,const QWidget* w=nullptr) const override{
        const QRect r=o->rect;
        const QRect arrows(r.right()-arrowWidth+1,r.top(),arrowWidth,r.height());
        if(c==CC_ComboBox){
            auto box=qstyleoption_cast<const QStyleOptionComboBox*>(o);
            if(box&&!box->editable){
                if(sc==SC_ComboBoxArrow)return visualRect(o->direction,r,QRect(r.right()-pickerArrow+1,r.top(),pickerArrow,r.height()));
                if(sc==SC_ComboBoxEditField)return visualRect(o->direction,r,r.adjusted(12,0,-pickerArrow,-1));
            }
        }
        if(c==CC_SpinBox){
            auto box=qstyleoption_cast<const QStyleOptionSpinBox*>(o);
            const bool buttons=box&&box->buttonSymbols!=QAbstractSpinBox::NoButtons;
            if(sc==SC_SpinBoxEditField)return visualRect(o->direction,r,r.adjusted(7,1,buttons?-arrowWidth:-7,-1));
            if(sc==SC_SpinBoxUp||sc==SC_SpinBoxDown){
                if(!buttons)return {};
                const int half=r.height()/2;
                return visualRect(o->direction,r,sc==SC_SpinBoxUp?
                    arrows.adjusted(0,0,0,half-r.height()):arrows.adjusted(0,half,0,0));
            }
        }
        return QProxyStyle::subControlRect(c,o,sc,w);
    }

    void drawComplexControl(ComplexControl c,const QStyleOptionComplex* o,QPainter* p,const QWidget* w=nullptr) const override{
        const bool enabled=o->state & State_Enabled;
        if(c==CC_ComboBox){
            auto box=qstyleoption_cast<const QStyleOptionComboBox*>(o);
            if(box&&!box->editable){
                const auto mid=QRectF(subControlRect(c,o,SC_ComboBoxArrow,w)).center();
                picker(p,box,mid);
                return;
            }
        }
        if(c==CC_SpinBox){
            if(auto box=qstyleoption_cast<const QStyleOptionSpinBox*>(o)){
                p->save();
                surface(p,o);
                for(auto part:{SC_SpinBoxUp,SC_SpinBoxDown}){
                    const QRectF button=subControlRect(c,o,part,w);
                    if(button.isEmpty())continue;
                    const bool up=part==SC_SpinBoxUp;
                    const bool active=enabled&&(box->stepEnabled & (up?QAbstractSpinBox::StepUpEnabled:QAbstractSpinBox::StepDownEnabled));
                    const bool hover=active&&(o->activeSubControls & part)&&(o->state & State_MouseOver);
                    const bool pressed=hover&&(o->state & State_Sunken);
                    if(hover){
                        p->setPen(Qt::NoPen);p->setBrush(gray(0,pressed?42:18));
                        p->drawRoundedRect(button.adjusted(2,up?2:0,-3,up?0:-2),4,4);
                    }
                    chevron(p,button.center()+QPointF(0,up?2:-2),up?-1:1,active,pressed);
                }
                p->restore();
                return;
            }
        }
        QProxyStyle::drawComplexControl(c,o,p,w);
    }
};
