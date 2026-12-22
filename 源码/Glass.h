#pragma once
#include <QPushButton>
#include <QTabBar>
#include <QVariantAnimation>
#include <QWidget>

class QApplication;
class QComboBox;
void useNeutralPalette(QApplication& app);
void setupGlassPicker(QComboBox* box);
void drawGlassReadout(QPainter& painter,const QRectF& rect);

class GlassCanvas final : public QWidget {
public:
    static constexpr int cornerRadius=24;
    explicit GlassCanvas(QWidget* parent=nullptr);
    bool desktopGlass() const{return hasBackdrop;}
    void setDesktopGlass(bool enabled){
        if(hasBackdrop!=enabled){hasBackdrop=enabled;update();}
    }
private:
    bool hasBackdrop=false;
    void paintEvent(QPaintEvent*) override;
};

class GlassTabs final : public QTabBar {
public:
    explicit GlassTabs(QWidget* parent=nullptr);
    QSize tabSizeHint(int index) const override;
    QSize minimumTabSizeHint(int index) const override;
private:
    void paintEvent(QPaintEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void leaveEvent(QEvent*) override;
    QVariantAnimation glide;
    QPoint cursorPoint{-1,-1};
    qreal position=0;
};

class GlassButton final : public QPushButton {
public:
    enum class Action { Sampling, Run, Inspect, Export };
    explicit GlassButton(QWidget* parent=nullptr);
    void setAction(Action value);
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
private:
    bool compact()const{return action==Action::Inspect||action==Action::Export;}
    Action action=Action::Sampling;
    void paintEvent(QPaintEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void leaveEvent(QEvent*) override;
    QPoint cursorPoint{-1,-1};
};
