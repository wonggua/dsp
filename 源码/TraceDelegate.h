#pragma once

#include "Dsp.h"
#include <QPainter>
#include <QStyledItemDelegate>
#include <algorithm>
#include <cmath>

// These signal thumbnails share the full 16-symbol time span. Normalize each
// stage independently so that even low-power noise remains visible.
class TraceDelegate final : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    static QPolygonF preview(const dsp::Signal& samples,bool digital){
        QPolygonF line;
        if(samples.size()<2)return line;
        double peak=0;
        for(double value:samples)peak=std::max(peak,std::abs(value));
        if(peak<1e-12)peak=1;
        const double dx=previewWidth/(samples.size()-1.);
        line.reserve(int(samples.size())+16);
        for(size_t i=0;i<samples.size();++i){
            double x=i*dx;
            double y=-9.*samples[i]/peak;
            if(digital&&i&&samples[i]!=samples[i-1])line.append({x,line.last().y()});
            line.append({x,y});
        }
        return line;
    }

    QSize sizeHint(const QStyleOptionViewItem&,const QModelIndex&) const override{
        return {218,34};
    }
    void paint(QPainter* p,const QStyleOptionViewItem& option,const QModelIndex& index) const override{
        p->save();
        const QRect r=option.rect;
        const bool current=option.state & QStyle::State_Selected;
        p->setRenderHint(QPainter::Antialiasing);
        if(current||(option.state&QStyle::State_MouseOver)){
            const QRectF face=QRectF(r).adjusted(1,.8,-1,-.8);
            p->setPen(Qt::NoPen);
            if(current){
                p->setPen(QPen(QColor(63,63,63,30),1));
                p->setBrush(Qt::NoBrush);
                p->drawRoundedRect(face.translated(0,1),13,13);
                p->setPen(QPen(QColor(255,255,255,236),1.2));
                p->setBrush(Qt::white);
            }else p->setBrush(QColor(0,0,0,8));
            p->drawRoundedRect(face,13,13);
        }
        p->setFont(option.font);
        p->setPen(QColor(current?"#111111":"#333333"));
        p->drawText(r.adjusted(12,0,0,0),Qt::AlignVCenter|Qt::AlignLeft,index.data().toString());

        const auto line=index.data(Qt::UserRole).value<QPolygonF>();
        p->translate(r.right()-previewWidth-8,r.center().y());
        p->setPen(QPen(QColor(current?"#171717":"#636363"),current?1.3:1.0));
        p->drawPolyline(line);
        p->restore();
    }

private:
    static constexpr int previewWidth=108;
};

