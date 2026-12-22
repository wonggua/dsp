/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "Glass.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    GlassCanvas *centralwidget;
    QHBoxLayout *bodyLayout;
    QVBoxLayout *sideInset;
    QWidget *parameterRail;
    QVBoxLayout *railLayout;
    QListWidget *extKind;
    QGridLayout *commonGrid;
    QLabel *studentIdLabel;
    QLineEdit *studentId;
    QLabel *modulationLabel;
    QComboBox *modulation;
    QLabel *firMethodLabel;
    QComboBox *firMethod;
    QLabel *firOrderLabel;
    QComboBox *firOrder;
    QStackedWidget *controlPages;
    QWidget *settingsPage0;
    QVBoxLayout *settingsLayout0;
    QGridLayout *settingsGrid0;
    QLabel *snrDbLabel;
    QDoubleSpinBox *snrDb;
    QCheckBox *cleanChannel;
    QListWidget *testPoint;
    QWidget *settingsPage1;
    QVBoxLayout *settingsLayout1;
    QGridLayout *settingsGrid1;
    QLabel *filterTypeLabel;
    QComboBox *filterType;
    QLabel *windowTypeLabel;
    QComboBox *windowType;
    QCheckBox *overlayMethod;
    QTableWidget *tapTable;
    QWidget *settingsPage2;
    QVBoxLayout *settingsLayout2;
    QGridLayout *settingsGrid2;
    QLabel *comparisonModeLabel;
    QComboBox *comparisonMode;
    QLabel *bitCountLabel;
    QSpinBox *bitCount;
    QLabel *ebn0StartLabel;
    QSpinBox *ebn0Start;
    QLabel *ebn0EndLabel;
    QSpinBox *ebn0End;
    QLabel *ebn0StepLabel;
    QSpinBox *ebn0Step;
    QSpacerItem *scanStretch;
    QWidget *extControls;
    QVBoxLayout *extControlsLayout;
    QGridLayout *extGrid;
    QLabel *extSourceLabel;
    QLineEdit *extSource;
    QLabel *extNoiseLabel;
    QDoubleSpinBox *extDb;
    QLabel *extSeedLabel;
    QSpinBox *extSeed;
    QLabel *extDelayLabel;
    QSpinBox *extDelay;
    QSpacerItem *extSpace;
    QVBoxLayout *mainLayout;
    QWidget *toolbar;
    QHBoxLayout *toolbarLayout;
    GlassTabs *pageSelector;
    QSpacerItem *toolbarSpace;
    GlassButton *samplingSettings;
    GlassButton *runLink;
    GlassButton *designFilter;
    GlassButton *runSweep;
    GlassButton *extRun;
    QStackedWidget *resultPages;
    QWidget *linkPage;
    QVBoxLayout *linkPageLayout;
    QWidget *decisionStrip;
    QHBoxLayout *decisionRow;
    QLabel *txCaption;
    QLabel *txValue;
    QLabel *rxCaption;
    QLabel *rxValue;
    QLabel *errorsCaption;
    QLabel *errorsValue;
    QLabel *bitsCaption;
    QLabel *rxBits;
    QSpacerItem *readoutSpace;
    GlassButton *inspectBits;
    QVBoxLayout *linkPageLayoutPlots;
    QVBoxLayout *timePlotGroupLayout;
    QLabel *timePlotGroupTitle;
    QWidget *timePlot;
    QVBoxLayout *timePlotEmptyLayout;
    QLabel *timePlotEmpty;
    QVBoxLayout *spectrumPlotGroupLayout;
    QLabel *spectrumPlotGroupTitle;
    QWidget *spectrumPlot;
    QVBoxLayout *spectrumPlotEmptyLayout;
    QLabel *spectrumPlotEmpty;
    QWidget *firPage;
    QVBoxLayout *firPageLayout;
    QVBoxLayout *firPageLayoutPlots;
    QVBoxLayout *responsePlotGroupLayout;
    QLabel *responsePlotGroupTitle;
    QWidget *responsePlot;
    QVBoxLayout *responsePlotEmptyLayout;
    QLabel *responsePlotEmpty;
    QVBoxLayout *impulsePlotGroupLayout;
    QLabel *impulsePlotGroupTitle;
    QWidget *impulsePlot;
    QVBoxLayout *impulsePlotEmptyLayout;
    QLabel *impulsePlotEmpty;
    QWidget *performancePage;
    QVBoxLayout *performancePageLayout;
    QVBoxLayout *berPlotGroupLayout;
    QLabel *berPlotGroupTitle;
    QWidget *berPlot;
    QVBoxLayout *berPlotEmptyLayout;
    QLabel *berPlotEmpty;
    QVBoxLayout *resultsGroupLayout;
    QHBoxLayout *resultHeading;
    QLabel *resultsGroupTitle;
    QSpacerItem *resultSpace;
    GlassButton *exportResults;
    QTableWidget *resultsTable;
    QWidget *extResults;
    QVBoxLayout *extResultsLayout;
    QLabel *extTitle;
    QWidget *extPlot;
    QVBoxLayout *extCanvasLayout;
    QTableWidget *extTable;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1348, 912);
        centralwidget = new GlassCanvas(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        bodyLayout = new QHBoxLayout(centralwidget);
        bodyLayout->setSpacing(0);
        bodyLayout->setObjectName(QString::fromUtf8("bodyLayout"));
        bodyLayout->setContentsMargins(11, 0, 0, 0);
        sideInset = new QVBoxLayout();
        sideInset->setSpacing(0);
        sideInset->setObjectName(QString::fromUtf8("sideInset"));
        sideInset->setContentsMargins(0, 11, 0, 11);
        parameterRail = new QWidget(centralwidget);
        parameterRail->setObjectName(QString::fromUtf8("parameterRail"));
        railLayout = new QVBoxLayout(parameterRail);
        railLayout->setSpacing(8);
        railLayout->setObjectName(QString::fromUtf8("railLayout"));
        railLayout->setContentsMargins(17, 17, 17, 16);
        extKind = new QListWidget(parameterRail);
        new QListWidgetItem(extKind);
        new QListWidgetItem(extKind);
        new QListWidgetItem(extKind);
        new QListWidgetItem(extKind);
        new QListWidgetItem(extKind);
        new QListWidgetItem(extKind);
        extKind->setObjectName(QString::fromUtf8("extKind"));

        railLayout->addWidget(extKind);

        commonGrid = new QGridLayout();
        commonGrid->setObjectName(QString::fromUtf8("commonGrid"));
        commonGrid->setHorizontalSpacing(8);
        commonGrid->setVerticalSpacing(7);
        studentIdLabel = new QLabel(parameterRail);
        studentIdLabel->setObjectName(QString::fromUtf8("studentIdLabel"));

        commonGrid->addWidget(studentIdLabel, 0, 0, 1, 1);

        studentId = new QLineEdit(parameterRail);
        studentId->setObjectName(QString::fromUtf8("studentId"));

        commonGrid->addWidget(studentId, 0, 1, 1, 1);

        modulationLabel = new QLabel(parameterRail);
        modulationLabel->setObjectName(QString::fromUtf8("modulationLabel"));

        commonGrid->addWidget(modulationLabel, 1, 0, 1, 1);

        modulation = new QComboBox(parameterRail);
        modulation->addItem(QString());
        modulation->addItem(QString());
        modulation->addItem(QString());
        modulation->setObjectName(QString::fromUtf8("modulation"));

        commonGrid->addWidget(modulation, 1, 1, 1, 1);

        firMethodLabel = new QLabel(parameterRail);
        firMethodLabel->setObjectName(QString::fromUtf8("firMethodLabel"));

        commonGrid->addWidget(firMethodLabel, 2, 0, 1, 1);

        firMethod = new QComboBox(parameterRail);
        firMethod->addItem(QString());
        firMethod->addItem(QString());
        firMethod->setObjectName(QString::fromUtf8("firMethod"));

        commonGrid->addWidget(firMethod, 2, 1, 1, 1);

        firOrderLabel = new QLabel(parameterRail);
        firOrderLabel->setObjectName(QString::fromUtf8("firOrderLabel"));

        commonGrid->addWidget(firOrderLabel, 3, 0, 1, 1);

        firOrder = new QComboBox(parameterRail);
        firOrder->addItem(QString());
        firOrder->addItem(QString());
        firOrder->addItem(QString());
        firOrder->addItem(QString());
        firOrder->addItem(QString());
        firOrder->addItem(QString());
        firOrder->setObjectName(QString::fromUtf8("firOrder"));

        commonGrid->addWidget(firOrder, 3, 1, 1, 1);

        commonGrid->setColumnStretch(1, 1);

        railLayout->addLayout(commonGrid);

        controlPages = new QStackedWidget(parameterRail);
        controlPages->setObjectName(QString::fromUtf8("controlPages"));
        settingsPage0 = new QWidget();
        settingsPage0->setObjectName(QString::fromUtf8("settingsPage0"));
        settingsLayout0 = new QVBoxLayout(settingsPage0);
        settingsLayout0->setSpacing(8);
        settingsLayout0->setObjectName(QString::fromUtf8("settingsLayout0"));
        settingsLayout0->setContentsMargins(0, 0, 0, 0);
        settingsGrid0 = new QGridLayout();
        settingsGrid0->setSpacing(7);
        settingsGrid0->setObjectName(QString::fromUtf8("settingsGrid0"));
        settingsGrid0->setContentsMargins(0, 0, 0, 0);
        snrDbLabel = new QLabel(settingsPage0);
        snrDbLabel->setObjectName(QString::fromUtf8("snrDbLabel"));

        settingsGrid0->addWidget(snrDbLabel, 0, 0, 1, 1);

        snrDb = new QDoubleSpinBox(settingsPage0);
        snrDb->setObjectName(QString::fromUtf8("snrDb"));
        snrDb->setMinimum(-30.000000000000000);
        snrDb->setMaximum(80.000000000000000);
        snrDb->setValue(12.000000000000000);

        settingsGrid0->addWidget(snrDb, 0, 1, 1, 1);

        cleanChannel = new QCheckBox(settingsPage0);
        cleanChannel->setObjectName(QString::fromUtf8("cleanChannel"));

        settingsGrid0->addWidget(cleanChannel, 1, 1, 1, 1);

        settingsGrid0->setColumnStretch(1, 1);

        settingsLayout0->addLayout(settingsGrid0);

        testPoint = new QListWidget(settingsPage0);
        new QListWidgetItem(testPoint);
        new QListWidgetItem(testPoint);
        new QListWidgetItem(testPoint);
        new QListWidgetItem(testPoint);
        new QListWidgetItem(testPoint);
        new QListWidgetItem(testPoint);
        new QListWidgetItem(testPoint);
        new QListWidgetItem(testPoint);
        new QListWidgetItem(testPoint);
        testPoint->setObjectName(QString::fromUtf8("testPoint"));

        settingsLayout0->addWidget(testPoint);

        settingsLayout0->setStretch(1, 1);
        controlPages->addWidget(settingsPage0);
        settingsPage1 = new QWidget();
        settingsPage1->setObjectName(QString::fromUtf8("settingsPage1"));
        settingsLayout1 = new QVBoxLayout(settingsPage1);
        settingsLayout1->setSpacing(8);
        settingsLayout1->setObjectName(QString::fromUtf8("settingsLayout1"));
        settingsLayout1->setContentsMargins(0, 0, 0, 0);
        settingsGrid1 = new QGridLayout();
        settingsGrid1->setObjectName(QString::fromUtf8("settingsGrid1"));
        settingsGrid1->setHorizontalSpacing(8);
        settingsGrid1->setVerticalSpacing(7);
        filterTypeLabel = new QLabel(settingsPage1);
        filterTypeLabel->setObjectName(QString::fromUtf8("filterTypeLabel"));

        settingsGrid1->addWidget(filterTypeLabel, 0, 0, 1, 1);

        filterType = new QComboBox(settingsPage1);
        filterType->addItem(QString());
        filterType->addItem(QString());
        filterType->setObjectName(QString::fromUtf8("filterType"));

        settingsGrid1->addWidget(filterType, 0, 1, 1, 1);

        windowTypeLabel = new QLabel(settingsPage1);
        windowTypeLabel->setObjectName(QString::fromUtf8("windowTypeLabel"));

        settingsGrid1->addWidget(windowTypeLabel, 1, 0, 1, 1);

        windowType = new QComboBox(settingsPage1);
        windowType->addItem(QString());
        windowType->addItem(QString());
        windowType->addItem(QString());
        windowType->addItem(QString());
        windowType->setObjectName(QString::fromUtf8("windowType"));

        settingsGrid1->addWidget(windowType, 1, 1, 1, 1);

        settingsGrid1->setColumnStretch(1, 1);

        settingsLayout1->addLayout(settingsGrid1);

        overlayMethod = new QCheckBox(settingsPage1);
        overlayMethod->setObjectName(QString::fromUtf8("overlayMethod"));

        settingsLayout1->addWidget(overlayMethod);

        tapTable = new QTableWidget(settingsPage1);
        tapTable->setObjectName(QString::fromUtf8("tapTable"));

        settingsLayout1->addWidget(tapTable);

        settingsLayout1->setStretch(2, 1);
        controlPages->addWidget(settingsPage1);
        settingsPage2 = new QWidget();
        settingsPage2->setObjectName(QString::fromUtf8("settingsPage2"));
        settingsLayout2 = new QVBoxLayout(settingsPage2);
        settingsLayout2->setSpacing(8);
        settingsLayout2->setObjectName(QString::fromUtf8("settingsLayout2"));
        settingsLayout2->setContentsMargins(0, 0, 0, 0);
        settingsGrid2 = new QGridLayout();
        settingsGrid2->setObjectName(QString::fromUtf8("settingsGrid2"));
        settingsGrid2->setHorizontalSpacing(8);
        settingsGrid2->setVerticalSpacing(7);
        comparisonModeLabel = new QLabel(settingsPage2);
        comparisonModeLabel->setObjectName(QString::fromUtf8("comparisonModeLabel"));

        settingsGrid2->addWidget(comparisonModeLabel, 0, 0, 1, 1);

        comparisonMode = new QComboBox(settingsPage2);
        comparisonMode->addItem(QString());
        comparisonMode->addItem(QString());
        comparisonMode->addItem(QString());
        comparisonMode->setObjectName(QString::fromUtf8("comparisonMode"));

        settingsGrid2->addWidget(comparisonMode, 0, 1, 1, 1);

        bitCountLabel = new QLabel(settingsPage2);
        bitCountLabel->setObjectName(QString::fromUtf8("bitCountLabel"));

        settingsGrid2->addWidget(bitCountLabel, 1, 0, 1, 1);

        bitCount = new QSpinBox(settingsPage2);
        bitCount->setObjectName(QString::fromUtf8("bitCount"));
        bitCount->setMinimum(100);
        bitCount->setMaximum(10000000);
        bitCount->setValue(10000);

        settingsGrid2->addWidget(bitCount, 1, 1, 1, 1);

        ebn0StartLabel = new QLabel(settingsPage2);
        ebn0StartLabel->setObjectName(QString::fromUtf8("ebn0StartLabel"));

        settingsGrid2->addWidget(ebn0StartLabel, 2, 0, 1, 1);

        ebn0Start = new QSpinBox(settingsPage2);
        ebn0Start->setObjectName(QString::fromUtf8("ebn0Start"));
        ebn0Start->setMinimum(-30);
        ebn0Start->setMaximum(80);
        ebn0Start->setValue(0);

        settingsGrid2->addWidget(ebn0Start, 2, 1, 1, 1);

        ebn0EndLabel = new QLabel(settingsPage2);
        ebn0EndLabel->setObjectName(QString::fromUtf8("ebn0EndLabel"));

        settingsGrid2->addWidget(ebn0EndLabel, 3, 0, 1, 1);

        ebn0End = new QSpinBox(settingsPage2);
        ebn0End->setObjectName(QString::fromUtf8("ebn0End"));
        ebn0End->setMinimum(-30);
        ebn0End->setMaximum(80);
        ebn0End->setValue(12);

        settingsGrid2->addWidget(ebn0End, 3, 1, 1, 1);

        ebn0StepLabel = new QLabel(settingsPage2);
        ebn0StepLabel->setObjectName(QString::fromUtf8("ebn0StepLabel"));

        settingsGrid2->addWidget(ebn0StepLabel, 4, 0, 1, 1);

        ebn0Step = new QSpinBox(settingsPage2);
        ebn0Step->setObjectName(QString::fromUtf8("ebn0Step"));
        ebn0Step->setMinimum(1);
        ebn0Step->setMaximum(30);
        ebn0Step->setValue(2);

        settingsGrid2->addWidget(ebn0Step, 4, 1, 1, 1);

        settingsGrid2->setColumnStretch(1, 1);

        settingsLayout2->addLayout(settingsGrid2);

        scanStretch = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);

        settingsLayout2->addItem(scanStretch);

        controlPages->addWidget(settingsPage2);
        extControls = new QWidget();
        extControls->setObjectName(QString::fromUtf8("extControls"));
        extControlsLayout = new QVBoxLayout(extControls);
        extControlsLayout->setSpacing(8);
        extControlsLayout->setObjectName(QString::fromUtf8("extControlsLayout"));
        extControlsLayout->setContentsMargins(0, 0, 0, 0);
        extGrid = new QGridLayout();
        extGrid->setSpacing(5);
        extGrid->setObjectName(QString::fromUtf8("extGrid"));
        extGrid->setContentsMargins(0, 0, 0, 0);
        extSourceLabel = new QLabel(extControls);
        extSourceLabel->setObjectName(QString::fromUtf8("extSourceLabel"));

        extGrid->addWidget(extSourceLabel, 0, 0, 1, 2);

        extSource = new QLineEdit(extControls);
        extSource->setObjectName(QString::fromUtf8("extSource"));
        extSource->setMaxLength(128);

        extGrid->addWidget(extSource, 1, 0, 1, 2);

        extNoiseLabel = new QLabel(extControls);
        extNoiseLabel->setObjectName(QString::fromUtf8("extNoiseLabel"));

        extGrid->addWidget(extNoiseLabel, 2, 0, 1, 1);

        extDb = new QDoubleSpinBox(extControls);
        extDb->setObjectName(QString::fromUtf8("extDb"));
        extDb->setMinimum(-20.000000000000000);
        extDb->setMaximum(80.000000000000000);
        extDb->setValue(6.000000000000000);

        extGrid->addWidget(extDb, 2, 1, 1, 1);

        extSeedLabel = new QLabel(extControls);
        extSeedLabel->setObjectName(QString::fromUtf8("extSeedLabel"));

        extGrid->addWidget(extSeedLabel, 3, 0, 1, 1);

        extSeed = new QSpinBox(extControls);
        extSeed->setObjectName(QString::fromUtf8("extSeed"));
        extSeed->setMaximum(999999);
        extSeed->setValue(731);

        extGrid->addWidget(extSeed, 3, 1, 1, 1);

        extDelayLabel = new QLabel(extControls);
        extDelayLabel->setObjectName(QString::fromUtf8("extDelayLabel"));

        extGrid->addWidget(extDelayLabel, 4, 0, 1, 1);

        extDelay = new QSpinBox(extControls);
        extDelay->setObjectName(QString::fromUtf8("extDelay"));
        extDelay->setMaximum(8);
        extDelay->setValue(2);

        extGrid->addWidget(extDelay, 4, 1, 1, 1);

        extGrid->setColumnStretch(1, 1);

        extControlsLayout->addLayout(extGrid);

        extSpace = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);

        extControlsLayout->addItem(extSpace);

        controlPages->addWidget(extControls);

        railLayout->addWidget(controlPages);

        railLayout->setStretch(2, 1);

        sideInset->addWidget(parameterRail);


        bodyLayout->addLayout(sideInset);

        mainLayout = new QVBoxLayout();
        mainLayout->setSpacing(0);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(0, 0, 0, 0);
        toolbar = new QWidget(centralwidget);
        toolbar->setObjectName(QString::fromUtf8("toolbar"));
        toolbarLayout = new QHBoxLayout(toolbar);
        toolbarLayout->setSpacing(3);
        toolbarLayout->setObjectName(QString::fromUtf8("toolbarLayout"));
        toolbarLayout->setContentsMargins(15, 6, 15, 3);
        pageSelector = new GlassTabs(toolbar);
        pageSelector->setObjectName(QString::fromUtf8("pageSelector"));

        toolbarLayout->addWidget(pageSelector);

        toolbarSpace = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        toolbarLayout->addItem(toolbarSpace);

        samplingSettings = new GlassButton(toolbar);
        samplingSettings->setObjectName(QString::fromUtf8("samplingSettings"));

        toolbarLayout->addWidget(samplingSettings);

        runLink = new GlassButton(toolbar);
        runLink->setObjectName(QString::fromUtf8("runLink"));

        toolbarLayout->addWidget(runLink);

        designFilter = new GlassButton(toolbar);
        designFilter->setObjectName(QString::fromUtf8("designFilter"));

        toolbarLayout->addWidget(designFilter);

        runSweep = new GlassButton(toolbar);
        runSweep->setObjectName(QString::fromUtf8("runSweep"));

        toolbarLayout->addWidget(runSweep);

        extRun = new GlassButton(toolbar);
        extRun->setObjectName(QString::fromUtf8("extRun"));

        toolbarLayout->addWidget(extRun);


        mainLayout->addWidget(toolbar);

        resultPages = new QStackedWidget(centralwidget);
        resultPages->setObjectName(QString::fromUtf8("resultPages"));
        linkPage = new QWidget();
        linkPage->setObjectName(QString::fromUtf8("linkPage"));
        linkPageLayout = new QVBoxLayout(linkPage);
        linkPageLayout->setSpacing(0);
        linkPageLayout->setObjectName(QString::fromUtf8("linkPageLayout"));
        linkPageLayout->setContentsMargins(0, 0, 0, 0);
        decisionStrip = new QWidget(linkPage);
        decisionStrip->setObjectName(QString::fromUtf8("decisionStrip"));
        decisionRow = new QHBoxLayout(decisionStrip);
        decisionRow->setSpacing(9);
        decisionRow->setObjectName(QString::fromUtf8("decisionRow"));
        decisionRow->setContentsMargins(20, 1, 16, 3);
        txCaption = new QLabel(decisionStrip);
        txCaption->setObjectName(QString::fromUtf8("txCaption"));

        decisionRow->addWidget(txCaption);

        txValue = new QLabel(decisionStrip);
        txValue->setObjectName(QString::fromUtf8("txValue"));

        decisionRow->addWidget(txValue);

        rxCaption = new QLabel(decisionStrip);
        rxCaption->setObjectName(QString::fromUtf8("rxCaption"));

        decisionRow->addWidget(rxCaption);

        rxValue = new QLabel(decisionStrip);
        rxValue->setObjectName(QString::fromUtf8("rxValue"));

        decisionRow->addWidget(rxValue);

        errorsCaption = new QLabel(decisionStrip);
        errorsCaption->setObjectName(QString::fromUtf8("errorsCaption"));

        decisionRow->addWidget(errorsCaption);

        errorsValue = new QLabel(decisionStrip);
        errorsValue->setObjectName(QString::fromUtf8("errorsValue"));

        decisionRow->addWidget(errorsValue);

        bitsCaption = new QLabel(decisionStrip);
        bitsCaption->setObjectName(QString::fromUtf8("bitsCaption"));

        decisionRow->addWidget(bitsCaption);

        rxBits = new QLabel(decisionStrip);
        rxBits->setObjectName(QString::fromUtf8("rxBits"));
        rxBits->setTextFormat(Qt::RichText);
        rxBits->setTextInteractionFlags(Qt::TextSelectableByMouse);

        decisionRow->addWidget(rxBits);

        readoutSpace = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        decisionRow->addItem(readoutSpace);

        inspectBits = new GlassButton(decisionStrip);
        inspectBits->setObjectName(QString::fromUtf8("inspectBits"));

        decisionRow->addWidget(inspectBits);


        linkPageLayout->addWidget(decisionStrip);

        linkPageLayoutPlots = new QVBoxLayout();
        linkPageLayoutPlots->setSpacing(0);
        linkPageLayoutPlots->setObjectName(QString::fromUtf8("linkPageLayoutPlots"));
        timePlotGroupLayout = new QVBoxLayout();
        timePlotGroupLayout->setSpacing(5);
        timePlotGroupLayout->setObjectName(QString::fromUtf8("timePlotGroupLayout"));
        timePlotGroupLayout->setContentsMargins(20, 10, 20, 9);
        timePlotGroupTitle = new QLabel(linkPage);
        timePlotGroupTitle->setObjectName(QString::fromUtf8("timePlotGroupTitle"));

        timePlotGroupLayout->addWidget(timePlotGroupTitle);

        timePlot = new QWidget(linkPage);
        timePlot->setObjectName(QString::fromUtf8("timePlot"));
        timePlot->setMinimumSize(QSize(120, 90));
        timePlotEmptyLayout = new QVBoxLayout(timePlot);
        timePlotEmptyLayout->setObjectName(QString::fromUtf8("timePlotEmptyLayout"));
        timePlotEmpty = new QLabel(timePlot);
        timePlotEmpty->setObjectName(QString::fromUtf8("timePlotEmpty"));
        timePlotEmpty->setAlignment(Qt::AlignCenter);

        timePlotEmptyLayout->addWidget(timePlotEmpty);


        timePlotGroupLayout->addWidget(timePlot);

        timePlotGroupLayout->setStretch(1, 1);

        linkPageLayoutPlots->addLayout(timePlotGroupLayout);

        spectrumPlotGroupLayout = new QVBoxLayout();
        spectrumPlotGroupLayout->setSpacing(5);
        spectrumPlotGroupLayout->setObjectName(QString::fromUtf8("spectrumPlotGroupLayout"));
        spectrumPlotGroupLayout->setContentsMargins(20, 10, 20, 9);
        spectrumPlotGroupTitle = new QLabel(linkPage);
        spectrumPlotGroupTitle->setObjectName(QString::fromUtf8("spectrumPlotGroupTitle"));

        spectrumPlotGroupLayout->addWidget(spectrumPlotGroupTitle);

        spectrumPlot = new QWidget(linkPage);
        spectrumPlot->setObjectName(QString::fromUtf8("spectrumPlot"));
        spectrumPlot->setMinimumSize(QSize(120, 90));
        spectrumPlotEmptyLayout = new QVBoxLayout(spectrumPlot);
        spectrumPlotEmptyLayout->setObjectName(QString::fromUtf8("spectrumPlotEmptyLayout"));
        spectrumPlotEmpty = new QLabel(spectrumPlot);
        spectrumPlotEmpty->setObjectName(QString::fromUtf8("spectrumPlotEmpty"));
        spectrumPlotEmpty->setAlignment(Qt::AlignCenter);

        spectrumPlotEmptyLayout->addWidget(spectrumPlotEmpty);


        spectrumPlotGroupLayout->addWidget(spectrumPlot);

        spectrumPlotGroupLayout->setStretch(1, 1);

        linkPageLayoutPlots->addLayout(spectrumPlotGroupLayout);

        linkPageLayoutPlots->setStretch(0, 1);
        linkPageLayoutPlots->setStretch(1, 1);

        linkPageLayout->addLayout(linkPageLayoutPlots);

        linkPageLayout->setStretch(1, 1);
        resultPages->addWidget(linkPage);
        firPage = new QWidget();
        firPage->setObjectName(QString::fromUtf8("firPage"));
        firPageLayout = new QVBoxLayout(firPage);
        firPageLayout->setSpacing(1);
        firPageLayout->setObjectName(QString::fromUtf8("firPageLayout"));
        firPageLayout->setContentsMargins(0, 0, 0, 0);
        firPageLayoutPlots = new QVBoxLayout();
        firPageLayoutPlots->setSpacing(0);
        firPageLayoutPlots->setObjectName(QString::fromUtf8("firPageLayoutPlots"));
        responsePlotGroupLayout = new QVBoxLayout();
        responsePlotGroupLayout->setSpacing(5);
        responsePlotGroupLayout->setObjectName(QString::fromUtf8("responsePlotGroupLayout"));
        responsePlotGroupLayout->setContentsMargins(20, 10, 20, 9);
        responsePlotGroupTitle = new QLabel(firPage);
        responsePlotGroupTitle->setObjectName(QString::fromUtf8("responsePlotGroupTitle"));

        responsePlotGroupLayout->addWidget(responsePlotGroupTitle);

        responsePlot = new QWidget(firPage);
        responsePlot->setObjectName(QString::fromUtf8("responsePlot"));
        responsePlot->setMinimumSize(QSize(120, 90));
        responsePlotEmptyLayout = new QVBoxLayout(responsePlot);
        responsePlotEmptyLayout->setObjectName(QString::fromUtf8("responsePlotEmptyLayout"));
        responsePlotEmpty = new QLabel(responsePlot);
        responsePlotEmpty->setObjectName(QString::fromUtf8("responsePlotEmpty"));
        responsePlotEmpty->setAlignment(Qt::AlignCenter);

        responsePlotEmptyLayout->addWidget(responsePlotEmpty);


        responsePlotGroupLayout->addWidget(responsePlot);

        responsePlotGroupLayout->setStretch(1, 1);

        firPageLayoutPlots->addLayout(responsePlotGroupLayout);

        impulsePlotGroupLayout = new QVBoxLayout();
        impulsePlotGroupLayout->setSpacing(5);
        impulsePlotGroupLayout->setObjectName(QString::fromUtf8("impulsePlotGroupLayout"));
        impulsePlotGroupLayout->setContentsMargins(20, 10, 20, 9);
        impulsePlotGroupTitle = new QLabel(firPage);
        impulsePlotGroupTitle->setObjectName(QString::fromUtf8("impulsePlotGroupTitle"));

        impulsePlotGroupLayout->addWidget(impulsePlotGroupTitle);

        impulsePlot = new QWidget(firPage);
        impulsePlot->setObjectName(QString::fromUtf8("impulsePlot"));
        impulsePlot->setMinimumSize(QSize(120, 90));
        impulsePlotEmptyLayout = new QVBoxLayout(impulsePlot);
        impulsePlotEmptyLayout->setObjectName(QString::fromUtf8("impulsePlotEmptyLayout"));
        impulsePlotEmpty = new QLabel(impulsePlot);
        impulsePlotEmpty->setObjectName(QString::fromUtf8("impulsePlotEmpty"));
        impulsePlotEmpty->setAlignment(Qt::AlignCenter);

        impulsePlotEmptyLayout->addWidget(impulsePlotEmpty);


        impulsePlotGroupLayout->addWidget(impulsePlot);

        impulsePlotGroupLayout->setStretch(1, 1);

        firPageLayoutPlots->addLayout(impulsePlotGroupLayout);

        firPageLayoutPlots->setStretch(0, 1);
        firPageLayoutPlots->setStretch(1, 1);

        firPageLayout->addLayout(firPageLayoutPlots);

        firPageLayout->setStretch(0, 1);
        resultPages->addWidget(firPage);
        performancePage = new QWidget();
        performancePage->setObjectName(QString::fromUtf8("performancePage"));
        performancePageLayout = new QVBoxLayout(performancePage);
        performancePageLayout->setSpacing(1);
        performancePageLayout->setObjectName(QString::fromUtf8("performancePageLayout"));
        performancePageLayout->setContentsMargins(0, 0, 0, 0);
        berPlotGroupLayout = new QVBoxLayout();
        berPlotGroupLayout->setSpacing(5);
        berPlotGroupLayout->setObjectName(QString::fromUtf8("berPlotGroupLayout"));
        berPlotGroupLayout->setContentsMargins(20, 10, 20, 9);
        berPlotGroupTitle = new QLabel(performancePage);
        berPlotGroupTitle->setObjectName(QString::fromUtf8("berPlotGroupTitle"));

        berPlotGroupLayout->addWidget(berPlotGroupTitle);

        berPlot = new QWidget(performancePage);
        berPlot->setObjectName(QString::fromUtf8("berPlot"));
        berPlot->setMinimumSize(QSize(120, 90));
        berPlotEmptyLayout = new QVBoxLayout(berPlot);
        berPlotEmptyLayout->setObjectName(QString::fromUtf8("berPlotEmptyLayout"));
        berPlotEmpty = new QLabel(berPlot);
        berPlotEmpty->setObjectName(QString::fromUtf8("berPlotEmpty"));
        berPlotEmpty->setAlignment(Qt::AlignCenter);

        berPlotEmptyLayout->addWidget(berPlotEmpty);


        berPlotGroupLayout->addWidget(berPlot);

        berPlotGroupLayout->setStretch(1, 1);

        performancePageLayout->addLayout(berPlotGroupLayout);

        resultsGroupLayout = new QVBoxLayout();
        resultsGroupLayout->setSpacing(2);
        resultsGroupLayout->setObjectName(QString::fromUtf8("resultsGroupLayout"));
        resultsGroupLayout->setContentsMargins(20, 1, 20, 14);
        resultHeading = new QHBoxLayout();
        resultHeading->setSpacing(10);
        resultHeading->setObjectName(QString::fromUtf8("resultHeading"));
        resultHeading->setContentsMargins(0, 0, 0, 0);
        resultsGroupTitle = new QLabel(performancePage);
        resultsGroupTitle->setObjectName(QString::fromUtf8("resultsGroupTitle"));

        resultHeading->addWidget(resultsGroupTitle);

        resultSpace = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        resultHeading->addItem(resultSpace);

        exportResults = new GlassButton(performancePage);
        exportResults->setObjectName(QString::fromUtf8("exportResults"));

        resultHeading->addWidget(exportResults);


        resultsGroupLayout->addLayout(resultHeading);

        resultsTable = new QTableWidget(performancePage);
        if (resultsTable->columnCount() < 6)
            resultsTable->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        resultsTable->setObjectName(QString::fromUtf8("resultsTable"));
        resultsTable->setShowGrid(false);
        resultsTable->horizontalHeader()->setStretchLastSection(true);

        resultsGroupLayout->addWidget(resultsTable);

        resultsGroupLayout->setStretch(1, 1);

        performancePageLayout->addLayout(resultsGroupLayout);

        performancePageLayout->setStretch(0, 3);
        performancePageLayout->setStretch(1, 2);
        resultPages->addWidget(performancePage);
        extResults = new QWidget();
        extResults->setObjectName(QString::fromUtf8("extResults"));
        extResultsLayout = new QVBoxLayout(extResults);
        extResultsLayout->setSpacing(8);
        extResultsLayout->setObjectName(QString::fromUtf8("extResultsLayout"));
        extResultsLayout->setContentsMargins(20, 14, 20, 14);
        extTitle = new QLabel(extResults);
        extTitle->setObjectName(QString::fromUtf8("extTitle"));

        extResultsLayout->addWidget(extTitle);

        extPlot = new QWidget(extResults);
        extPlot->setObjectName(QString::fromUtf8("extPlot"));
        extCanvasLayout = new QVBoxLayout(extPlot);
        extCanvasLayout->setObjectName(QString::fromUtf8("extCanvasLayout"));
        extCanvasLayout->setContentsMargins(0, 0, 0, 0);

        extResultsLayout->addWidget(extPlot);

        extTable = new QTableWidget(extResults);
        extTable->setObjectName(QString::fromUtf8("extTable"));

        extResultsLayout->addWidget(extTable);

        extResultsLayout->setStretch(1, 3);
        extResultsLayout->setStretch(2, 2);
        resultPages->addWidget(extResults);

        mainLayout->addWidget(resultPages);

        mainLayout->setStretch(1, 1);

        bodyLayout->addLayout(mainLayout);

        bodyLayout->setStretch(1, 1);
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);
        QObject::connect(pageSelector, SIGNAL(currentChanged(int)), controlPages, SLOT(setCurrentIndex(int)));
        QObject::connect(pageSelector, SIGNAL(currentChanged(int)), resultPages, SLOT(setCurrentIndex(int)));

        modulation->setCurrentIndex(2);
        firOrder->setCurrentIndex(3);
        windowType->setCurrentIndex(2);
        comparisonMode->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "UI", nullptr));
        MainWindow->setStyleSheet(QCoreApplication::translate("MainWindow", "QWidget {\n"
"    color: #242424;\n"
"    font-size: 16px; font-weight: bold;\n"
"    selection-background-color: #d7d7d7;\n"
"    selection-color: #111111;\n"
"}\n"
"QWidget#centralwidget { background: transparent; }\n"
"QWidget#parameterRail {\n"
"    min-width: 294px; max-width: 294px;\n"
"    background: transparent;\n"
"    border-radius: 24px;\n"
"}\n"
"QDialog { background: #ffffff; }\n"
"QWidget#decisionStrip {\n"
"    margin: 0 10px; border-radius: 20px;\n"
"    background: transparent;\n"
"}\n"
"QLabel[objectName$=\"Caption\"] { color: #42464a; }\n"
"QLabel[objectName$=\"Value\"] { font-size: 19px; padding-right: 6px; }\n"
"QLabel#rxBits { font-size: 18px; }\n"
"QLabel#errorsValue[wrong=\"true\"] { color: #000000; text-decoration: underline; }\n"
"QLabel#extTitle, QLabel#resultsGroupTitle { font-size: 18px; font-weight: bold; }\n"
"\n"
"QLineEdit, QComboBox, QAbstractSpinBox, QComboBox QAbstractItemView {\n"
"    font-weight: normal;\n"
"}\n"
"QLineEdit#studentId, QLineEdit#extSource {\n"
"    backgr"
                        "ound: #ffffff;\n"
"    border: 1px solid rgba(0,0,0,19);\n"
"    border-radius: 10px; min-height: 28px; padding: 1px 8px;\n"
"}\n"
"QLineEdit#studentId:focus, QLineEdit#extSource:focus { border-color: #777777; }\n"
"QWidget:disabled { color: #888888; }\n"
"QComboBox QAbstractItemView {\n"
"    background: transparent; border: none; outline: none;\n"
"}\n"
"QMenu, QToolTip {\n"
"    background: #ffffff; border: 1px solid #d3d3d3;\n"
"    selection-background-color: #dfdfdf; selection-color: #111111;\n"
"}\n"
"QToolTip { padding: 4px 7px; }\n"
"QMenu { padding: 4px; }\n"
"QMenu::item { padding: 6px 14px; border-radius: 6px; }\n"
"QMenu::item:selected { background: #dfdfdf; }\n"
"QPushButton {\n"
"    background: #ffffff;\n"
"    border: 1px solid #e2e2e2; border-radius: 14px;\n"
"    padding: 0 14px; min-height: 30px;\n"
"}\n"
"QPushButton:hover, QPushButton:focus { border-color: #ababab; background: #eaeaea; }\n"
"QPushButton:pressed { background: #dedede; }\n"
"QPushButton:disabled { background: #f4f4f4; borde"
                        "r-color: #eeeeee; }\n"
"QDialogButtonBox QPushButton:default { background: #303030; border-color: #222222; color: #ffffff; }\n"
"QDialogButtonBox QPushButton:default:hover { background: #404040; }\n"
"QDialogButtonBox QPushButton:default:pressed { background: #151515; }\n"
"QWidget#toolbar QPushButton, QPushButton#inspectBits, QPushButton#exportResults {\n"
"    padding: 0 12px; min-height: 36px; border-radius: 19px;\n"
"}\n"
"QListWidget { background: transparent; border: none; outline: none; }\n"
"QListWidget::item { height: 31px; padding-left: 11px; border-radius: 11px; }\n"
"QListWidget#extKind::item { height: 48px; border-radius: 24px; padding-left: 17px; }\n"
"QListWidget#extKind::item:selected { padding-left: 16px; }\n"
"QListWidget::item:hover { background: rgba(0,0,0,8); }\n"
"QListWidget::item:selected {\n"
"    background: #ffffff;\n"
"    border: 1px solid rgba(0,0,0,24); padding-left: 10px; color: #111111;\n"
"}\n"
"QTableWidget {\n"
"    background: transparent; alternate-background-color: rgba(3"
                        "7,56,72,10); gridline-color: #ebebeb;\n"
"    border: none;\n"
"}\n"
"QTableWidget#tapTable { alternate-background-color: rgba(255,255,255,30); border-radius: 10px; }\n"
"QTableWidget::item { padding: 0 6px; }\n"
"QTableWidget::item:selected { color: #111111; background: #dcdcdc; }\n"
"QHeaderView, QHeaderView::section, QTableCornerButton::section {\n"
"    background: transparent;\n"
"    color: #383838; border: none;\n"
"}\n"
"QHeaderView::section { padding: 4px 3px; }\n"
"QTableWidget#extTable::item { padding: 0 3px; }\n"
"QTableWidget#extTable QHeaderView::section { padding: 4px 1px; }\n"
"QScrollBar:vertical { width: 11px; background: transparent; margin: 0; }\n"
"QScrollBar::handle:vertical { background: rgba(0,0,0,54); min-height: 24px; margin: 2px; border-radius: 3px; }\n"
"QScrollBar::handle:vertical:hover { background: #999999; }\n"
"QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }\n"
"QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }", nullptr));

        const bool __sortingEnabled = extKind->isSortingEnabled();
        extKind->setSortingEnabled(false);
        QListWidgetItem *___qlistwidgetitem = extKind->item(0);
        ___qlistwidgetitem->setText(QCoreApplication::translate("MainWindow", "\351\207\217\345\214\226\347\240\201\345\236\213\346\257\224\350\276\203", nullptr));
        QListWidgetItem *___qlistwidgetitem1 = extKind->item(1);
        ___qlistwidgetitem1->setText(QCoreApplication::translate("MainWindow", "\351\234\215\345\244\253\346\233\274\347\274\226\347\240\201", nullptr));
        QListWidgetItem *___qlistwidgetitem2 = extKind->item(2);
        ___qlistwidgetitem2->setText(QCoreApplication::translate("MainWindow", "\344\277\241\351\201\223\347\272\240\351\224\231", nullptr));
        QListWidgetItem *___qlistwidgetitem3 = extKind->item(3);
        ___qlistwidgetitem3->setText(QCoreApplication::translate("MainWindow", "DPSK \345\267\256\345\210\206\350\247\243\350\260\203", nullptr));
        QListWidgetItem *___qlistwidgetitem4 = extKind->item(4);
        ___qlistwidgetitem4->setText(QCoreApplication::translate("MainWindow", "16-QAM \346\230\237\345\272\247\345\233\276", nullptr));
        QListWidgetItem *___qlistwidgetitem5 = extKind->item(5);
        ___qlistwidgetitem5->setText(QCoreApplication::translate("MainWindow", "\347\234\274\345\233\276\344\270\216\346\212\275\346\240\267\345\210\244\345\206\263", nullptr));
        extKind->setSortingEnabled(__sortingEnabled);

#if QT_CONFIG(accessibility)
        extKind->setAccessibleName(QCoreApplication::translate("MainWindow", "\345\256\236\351\252\214\351\241\271\347\233\256", nullptr));
#endif // QT_CONFIG(accessibility)
        studentIdLabel->setText(QCoreApplication::translate("MainWindow", "\345\255\246\345\217\267\345\220\216\345\233\233\344\275\215", nullptr));
        studentId->setInputMask(QCoreApplication::translate("MainWindow", "0000", nullptr));
        studentId->setText(QCoreApplication::translate("MainWindow", "0316", nullptr));
        modulationLabel->setText(QCoreApplication::translate("MainWindow", "\350\260\203\345\210\266\346\226\271\345\274\217", nullptr));
        modulation->setItemText(0, QCoreApplication::translate("MainWindow", "ASK  \347\247\273\345\271\205\351\224\256\346\216\247", nullptr));
        modulation->setItemText(1, QCoreApplication::translate("MainWindow", "FSK  \347\247\273\351\242\221\351\224\256\346\216\247", nullptr));
        modulation->setItemText(2, QCoreApplication::translate("MainWindow", "PSK  \347\247\273\347\233\270\351\224\256\346\216\247", nullptr));

        firMethodLabel->setText(QCoreApplication::translate("MainWindow", "FIR \346\226\271\346\263\225", nullptr));
        firMethod->setItemText(0, QCoreApplication::translate("MainWindow", "\347\252\227\345\207\275\346\225\260\346\263\225", nullptr));
        firMethod->setItemText(1, QCoreApplication::translate("MainWindow", "\351\242\221\347\216\207\351\207\207\346\240\267\346\263\225", nullptr));

        firOrderLabel->setText(QCoreApplication::translate("MainWindow", "\346\273\244\346\263\242\345\231\250\351\230\266\346\225\260", nullptr));
        firOrder->setItemText(0, QCoreApplication::translate("MainWindow", "32", nullptr));
        firOrder->setItemText(1, QCoreApplication::translate("MainWindow", "33", nullptr));
        firOrder->setItemText(2, QCoreApplication::translate("MainWindow", "63", nullptr));
        firOrder->setItemText(3, QCoreApplication::translate("MainWindow", "64", nullptr));
        firOrder->setItemText(4, QCoreApplication::translate("MainWindow", "127", nullptr));
        firOrder->setItemText(5, QCoreApplication::translate("MainWindow", "128", nullptr));

        snrDbLabel->setText(QCoreApplication::translate("MainWindow", "\344\277\241\345\231\252\346\257\224 (dB)", nullptr));
        cleanChannel->setText(QCoreApplication::translate("MainWindow", "\346\227\240\345\231\252\345\243\260\344\277\241\351\201\223", nullptr));

        const bool __sortingEnabled1 = testPoint->isSortingEnabled();
        testPoint->setSortingEnabled(false);
        QListWidgetItem *___qlistwidgetitem6 = testPoint->item(0);
        ___qlistwidgetitem6->setText(QCoreApplication::translate("MainWindow", "\345\237\272\345\270\246\350\276\223\345\205\245", nullptr));
        QListWidgetItem *___qlistwidgetitem7 = testPoint->item(1);
        ___qlistwidgetitem7->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201\344\275\216\351\200\232\350\276\223\345\207\272", nullptr));
        QListWidgetItem *___qlistwidgetitem8 = testPoint->item(2);
        ___qlistwidgetitem8->setText(QCoreApplication::translate("MainWindow", "\350\260\203\345\210\266\350\276\223\345\207\272", nullptr));
        QListWidgetItem *___qlistwidgetitem9 = testPoint->item(3);
        ___qlistwidgetitem9->setText(QCoreApplication::translate("MainWindow", "\344\277\241\351\201\223\345\231\252\345\243\260", nullptr));
        QListWidgetItem *___qlistwidgetitem10 = testPoint->item(4);
        ___qlistwidgetitem10->setText(QCoreApplication::translate("MainWindow", "\345\220\253\345\231\252\344\277\241\351\201\223\350\276\223\345\207\272", nullptr));
        QListWidgetItem *___qlistwidgetitem11 = testPoint->item(5);
        ___qlistwidgetitem11->setText(QCoreApplication::translate("MainWindow", "\346\216\245\346\224\266\345\270\246\351\200\232\350\276\223\345\207\272", nullptr));
        QListWidgetItem *___qlistwidgetitem12 = testPoint->item(6);
        ___qlistwidgetitem12->setText(QCoreApplication::translate("MainWindow", "\347\233\270\345\271\262\350\247\243\350\260\203\350\276\223\345\207\272", nullptr));
        QListWidgetItem *___qlistwidgetitem13 = testPoint->item(7);
        ___qlistwidgetitem13->setText(QCoreApplication::translate("MainWindow", "\346\216\245\346\224\266\344\275\216\351\200\232\350\276\223\345\207\272", nullptr));
        QListWidgetItem *___qlistwidgetitem14 = testPoint->item(8);
        ___qlistwidgetitem14->setText(QCoreApplication::translate("MainWindow", "\346\212\275\346\240\267\345\210\244\345\206\263", nullptr));
        testPoint->setSortingEnabled(__sortingEnabled1);

#if QT_CONFIG(accessibility)
        testPoint->setAccessibleName(QCoreApplication::translate("MainWindow", "\350\247\202\346\265\213\347\202\271", nullptr));
#endif // QT_CONFIG(accessibility)
        filterTypeLabel->setText(QCoreApplication::translate("MainWindow", "\347\261\273\345\236\213", nullptr));
        filterType->setItemText(0, QCoreApplication::translate("MainWindow", "\344\275\216\351\200\232 (LPF)", nullptr));
        filterType->setItemText(1, QCoreApplication::translate("MainWindow", "\345\270\246\351\200\232 (BPF)", nullptr));

        windowTypeLabel->setText(QCoreApplication::translate("MainWindow", "\347\252\227\345\207\275\346\225\260", nullptr));
        windowType->setItemText(0, QCoreApplication::translate("MainWindow", "\347\237\251\345\275\242\347\252\227", nullptr));
        windowType->setItemText(1, QCoreApplication::translate("MainWindow", "\346\261\211\345\256\201\347\252\227", nullptr));
        windowType->setItemText(2, QCoreApplication::translate("MainWindow", "\346\265\267\346\230\216\347\252\227", nullptr));
        windowType->setItemText(3, QCoreApplication::translate("MainWindow", "\345\270\203\350\216\261\345\205\213\346\233\274\347\252\227", nullptr));

        overlayMethod->setText(QCoreApplication::translate("MainWindow", "\345\217\240\345\212\240\345\217\246\344\270\200\347\247\215 FIR \346\226\271\346\263\225", nullptr));
        comparisonModeLabel->setText(QCoreApplication::translate("MainWindow", "\345\257\271\346\257\224\346\226\271\345\274\217", nullptr));
        comparisonMode->setItemText(0, QCoreApplication::translate("MainWindow", "\344\270\211\347\247\215\350\260\203\345\210\266\346\226\271\345\274\217", nullptr));
        comparisonMode->setItemText(1, QCoreApplication::translate("MainWindow", "\344\270\244\347\247\215 FIR \346\226\271\346\263\225", nullptr));
        comparisonMode->setItemText(2, QCoreApplication::translate("MainWindow", "\345\205\250\351\203\250\345\205\255\347\247\215\347\273\204\345\220\210", nullptr));

        bitCountLabel->setText(QCoreApplication::translate("MainWindow", "\346\257\217\347\202\271\346\257\224\347\211\271\346\225\260", nullptr));
        ebn0StartLabel->setText(QCoreApplication::translate("MainWindow", "\350\265\267\345\247\213 (dB)", nullptr));
        ebn0EndLabel->setText(QCoreApplication::translate("MainWindow", "\347\273\210\346\255\242 (dB)", nullptr));
        ebn0StepLabel->setText(QCoreApplication::translate("MainWindow", "\346\255\245\351\225\277 (dB)", nullptr));
        extSourceLabel->setText(QCoreApplication::translate("MainWindow", "\346\225\260\345\255\227\344\277\241\346\272\220", nullptr));
        extSource->setText(QCoreApplication::translate("MainWindow", "031600000000111233", nullptr));
        extNoiseLabel->setText(QCoreApplication::translate("MainWindow", "\344\277\241\345\231\252\345\217\202\346\225\260\357\274\210dB\357\274\211", nullptr));
        extSeedLabel->setText(QCoreApplication::translate("MainWindow", "\351\232\217\346\234\272\347\247\215\345\255\220", nullptr));
        extDelayLabel->setText(QCoreApplication::translate("MainWindow", "\346\234\200\345\244\247\346\227\266\345\273\266", nullptr));
        extDelay->setSuffix(QCoreApplication::translate("MainWindow", " \347\240\201\345\205\203", nullptr));
        samplingSettings->setText(QCoreApplication::translate("MainWindow", "\351\207\207\346\240\267\344\270\216\345\270\246\345\256\275", nullptr));
        runLink->setText(QCoreApplication::translate("MainWindow", "\350\277\220\350\241\214\344\273\277\347\234\237", nullptr));
        designFilter->setText(QCoreApplication::translate("MainWindow", "\350\256\241\347\256\227\345\223\215\345\272\224", nullptr));
        runSweep->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213\345\257\271\346\257\224", nullptr));
        extRun->setText(QCoreApplication::translate("MainWindow", "\350\277\220\350\241\214\345\256\236\351\252\214", nullptr));
        txCaption->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201\345\255\246\345\217\267", nullptr));
        txValue->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        rxCaption->setText(QCoreApplication::translate("MainWindow", "\346\216\245\346\224\266\345\255\246\345\217\267", nullptr));
        rxValue->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        errorsCaption->setText(QCoreApplication::translate("MainWindow", "\351\224\231\350\257\257\344\275\215\346\225\260", nullptr));
        errorsValue->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        bitsCaption->setText(QCoreApplication::translate("MainWindow", "\346\216\245\346\224\266\347\240\201", nullptr));
#if QT_CONFIG(tooltip)
        rxBits->setToolTip(QCoreApplication::translate("MainWindow", "\346\216\245\346\224\266\347\240\201\357\274\210\346\257\217\345\233\233\344\275\215\344\270\200\347\273\204\357\274\211", nullptr));
#endif // QT_CONFIG(tooltip)
        inspectBits->setText(QCoreApplication::translate("MainWindow", "\351\200\220\344\275\215\345\210\244\345\206\263", nullptr));
        timePlotGroupTitle->setText(QCoreApplication::translate("MainWindow", "\346\227\266\345\237\237\346\263\242\345\275\242", nullptr));
        timePlotEmpty->setStyleSheet(QCoreApplication::translate("MainWindow", "border: none; background: transparent;", nullptr));
        timePlotEmpty->setText(QCoreApplication::translate("MainWindow", "\347\255\211\345\276\205\350\277\220\350\241\214\344\273\277\347\234\237", nullptr));
        spectrumPlotGroupTitle->setText(QCoreApplication::translate("MainWindow", "\345\271\205\345\272\246\350\260\261", nullptr));
        spectrumPlotEmpty->setStyleSheet(QCoreApplication::translate("MainWindow", "border: none; background: transparent;", nullptr));
        spectrumPlotEmpty->setText(QCoreApplication::translate("MainWindow", "\347\255\211\345\276\205\350\277\220\350\241\214\344\273\277\347\234\237", nullptr));
        responsePlotGroupTitle->setText(QCoreApplication::translate("MainWindow", "\345\271\205\351\242\221\345\223\215\345\272\224", nullptr));
        responsePlotEmpty->setStyleSheet(QCoreApplication::translate("MainWindow", "border: none; background: transparent;", nullptr));
        responsePlotEmpty->setText(QCoreApplication::translate("MainWindow", "\347\255\211\345\276\205\350\256\241\347\256\227\346\273\244\346\263\242\345\231\250\345\223\215\345\272\224", nullptr));
        impulsePlotGroupTitle->setText(QCoreApplication::translate("MainWindow", "\345\215\225\344\275\215\345\206\262\346\277\200\345\223\215\345\272\224", nullptr));
        impulsePlotEmpty->setStyleSheet(QCoreApplication::translate("MainWindow", "border: none; background: transparent;", nullptr));
        impulsePlotEmpty->setText(QCoreApplication::translate("MainWindow", "\347\255\211\345\276\205\350\256\241\347\256\227\346\273\244\346\263\242\345\231\250\345\223\215\345\272\224", nullptr));
        berPlotGroupTitle->setText(QCoreApplication::translate("MainWindow", "\350\257\257\347\240\201\347\216\207\346\233\262\347\272\277", nullptr));
        berPlotEmpty->setStyleSheet(QCoreApplication::translate("MainWindow", "border: none; background: transparent;", nullptr));
        berPlotEmpty->setText(QCoreApplication::translate("MainWindow", "\347\255\211\345\276\205\346\200\247\350\203\275\345\257\271\346\257\224", nullptr));
        resultsGroupTitle->setText(QCoreApplication::translate("MainWindow", "\347\273\237\350\256\241\347\273\223\346\236\234", nullptr));
        exportResults->setText(QCoreApplication::translate("MainWindow", "\345\257\274\345\207\272 CSV", nullptr));
        QTableWidgetItem *___qtablewidgetitem = resultsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "\350\260\203\345\210\266\346\226\271\345\274\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = resultsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "FIR \346\226\271\346\263\225", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = resultsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "Eb/N\342\202\200\357\274\210dB\357\274\211", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = resultsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainWindow", "\346\265\213\350\257\225\346\257\224\347\211\271\346\225\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = resultsTable->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("MainWindow", "\351\224\231\350\257\257\344\275\215\346\225\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = resultsTable->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("MainWindow", "\350\257\257\347\240\201\347\216\207", nullptr));
        extTitle->setText(QCoreApplication::translate("MainWindow", "\345\256\236\351\252\214\347\273\223\346\236\234", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
