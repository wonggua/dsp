#pragma once
#include <QWidget>
#include <QVector>
#include <QPointF>
#include "Dsp.h"

class QLabel;
enum class Mark { Line, Lane, Step, Spectrum, Stem, Bars, Sample, Guide, Locator, Eye, Cloud, Target, Error };
struct Curve {
    QString name;
    QVector<QPointF> points;
    Mark mark=Mark::Line;
    int family=-1;
    bool dashed=false;
};
Curve series(QString name,const dsp::Signal& values,double dx);
class Plot final:public QWidget {
    QVector<Curve> curves;
    QString title,detailTitle,xUnit,yUnit;
    QString emptyMessage;
    QPointF cursorPos{-1,-1};
    bool logScale=false, squareAxes=false, enlarged=false;
    void draw(QPainter& p,QSize canvas,const QString& caption,QPointF cursor={-1,-1}) const;
    void enlarge();
    void paintEvent(QPaintEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void leaveEvent(QEvent*) override;
    void mouseDoubleClickEvent(QMouseEvent*) override;
    void contextMenuEvent(QContextMenuEvent*) override;
public:
    explicit Plot(QWidget* container,QLabel* heading=nullptr);
    void setEmptyMessage(QString message){emptyMessage=message;update();}
    QImage exportImage() const;
    bool exportPdf(const QString& path) const;
    void showData(QVector<Curve> data,QString x,QString y,bool logY=false,bool square=false,QString caption={});
};

