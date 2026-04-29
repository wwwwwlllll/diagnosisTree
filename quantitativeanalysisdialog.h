#ifndef QUANTITATIVEANALYSISDIALOG_H
#define QUANTITATIVEANALYSISDIALOG_H

#include <QDialog>
#include <QTabWidget>
#include <QTableWidget>
#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QTextEdit>
#include <QFormLayout>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QScrollArea>
#include <QStackedWidget>
#include <QListWidget>
#include <QListWidgetItem>
#include <QChart>
#include <QChartView>
#include <QBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include <QValueAxis>
#include <QHorizontalBarSeries>
#include <QPieSeries>
#include <QPieSlice>
#include <QAbstractAxis>
#include <QSharedPointer>
#include <QButtonGroup>
#include <QRadioButton>

#include "quantitativeanalysis.h"
#include "qualitativeanalysis.h"
#include "project.h"
#include "event.h"

QT_CHARTS_USE_NAMESPACE

/**
 * @brief 底事件概率编辑面板
 * 
 * 用于在定量分析前录入底事件的概率数据。
 * 支持两种输入方式：
 * 1. 直接输入概率值 (0 < P < 1)
 * 2. 输入失效率 + 任务时间 (P = 1 - e^(-λt))
 */
class ProbabilityDataEntryWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ProbabilityDataEntryWidget(QWidget *parent = nullptr);
    ~ProbabilityDataEntryWidget();

    void setProject(const QSharedPointer<Project> &project);
    void setQualitativeResult(const QualitativeAnalysisResult &result);
    
    void refreshEventList();
    void saveAllChanges();

signals:
    void dataModified();

private slots:
    void onEventSelectionChanged();
    void onInputModeChanged(int index);
    void onProbabilityValueChanged(double value);
    void onFailureRateChanged(double value);
    void onMissionTimeChanged(double value);
    void onFailureRateUnitChanged(const QString &text);
    void onMissionTimeUnitChanged(const QString &text);
    void onApplyCurrentClicked();
    void onResetCurrentClicked();
    void onScientificNotationToggled(bool checked);

private:
    void createUi();
    void loadEventToUi(const QString &eventId);
    void saveUiToEvent(const QString &eventId);
    void updateCalculatedProbability();
    QString formatScientificNumber(double value, int precision = 6);
    double parseScientificNumber(const QString &text);

    QSharedPointer<Project> m_project;
    QualitativeAnalysisResult m_qualitativeResult;
    QString m_currentEventId;
    bool m_isLoading;
    bool m_useScientificNotation;

    QListWidget *m_eventListWidget;
    QGroupBox *m_editorGroupBox;
    
    QComboBox *m_inputModeCombo;
    QWidget *m_directProbabilityWidget;
    QWidget *m_failureRateWidget;
    
    QDoubleSpinBox *m_probabilitySpin;
    QLineEdit *m_probabilityLineEdit;
    QPushButton *m_scientificToggleButton;
    
    QDoubleSpinBox *m_failureRateSpin;
    QLineEdit *m_failureRateLineEdit;
    QComboBox *m_failureRateUnitCombo;
    
    QDoubleSpinBox *m_missionTimeSpin;
    QLineEdit *m_missionTimeLineEdit;
    QComboBox *m_missionTimeUnitCombo;
    
    QLabel *m_calculatedProbabilityLabel;
    QLabel *m_effectiveProbabilityLabel;
    
    QPushButton *m_applyCurrentButton;
    QPushButton *m_resetCurrentButton;
};

/**
 * @brief 定量分析结果展示对话框
 * 
 * 该对话框用于展示FTA定量分析的结果，主要功能包括：
 * 1. 底事件概率数据录入面板
 * 2. 顶事件概率计算结果（基于最小割集的一阶近似）
 * 3. 三种重要度指标展示（概率重要度、FV重要度、关键重要度）
 * 4. 丰富的图表展示（柱状图、饼图、水平条形图）
 * 5. PDF报告导出功能
 */
class QuantitativeAnalysisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit QuantitativeAnalysisDialog(QWidget *parent = nullptr);
    ~QuantitativeAnalysisDialog();

    /**
     * @brief 设置项目并准备分析
     * @param project 项目对象
     */
    void setProject(const QSharedPointer<Project> &project);

private slots:
    void onRunQualitativeAnalysis();
    void onRunQuantitativeAnalysis();
    void onExportToPdf();
    void onReAnalyze();
    void onClose();
    void onTabChanged(int index);

private:
    void createUi();
    void createDataEntryTab();
    void createResultsTab();
    void createImportanceTab();
    void createChartsTab();
    void createSummaryTab();
    
    void runQualitativeAnalysisIfNeeded();
    void updateAllDisplays();
    
    void updateExecutiveSummary();
    void updateCutSetsTable();
    void updateImportanceTable();
    void updateTopEventProbabilityChart();
    void updateImportanceBarChart();
    void updateCutSetContributionPieChart();
    void updateCutSetProbabilityChart();
    
    bool generatePdf(const QString &filePath);
    void clearAllDisplays();
    
    QString formatProbabilityForDisplay(double value);
    QString formatImportanceForDisplay(double value);

    QSharedPointer<Project> m_project;
    QualitativeAnalysisResult m_qualitativeResult;
    QuantitativeAnalysisResult m_quantitativeResult;
    
    QualitativeAnalysis m_qualitativeEngine;
    QuantitativeAnalysis m_quantitativeEngine;
    
    bool m_qualitativeCompleted;
    bool m_quantitativeCompleted;

    QVBoxLayout *m_mainLayout;
    QTabWidget *m_tabWidget;
    
    QWidget *m_dataEntryTab;
    ProbabilityDataEntryWidget *m_dataEntryWidget;
    QPushButton *m_runQuantitativeButton;
    
    QWidget *m_resultsTab;
    QTextEdit *m_summaryText;
    QTableWidget *m_cutSetsTable;
    QLabel *m_topEventProbLabel;
    QLabel *m_validEventsLabel;
    QLabel *m_invalidEventsLabel;
    
    QWidget *m_importanceTab;
    QTableWidget *m_importanceTable;
    QChartView *m_importanceChartView;
    QWidget *m_importanceChartWidget;
    QComboBox *m_importanceTypeCombo;
    
    QWidget *m_chartsTab;
    QChartView *m_topEventChartView;
    QChartView *m_cutSetPieChartView;
    QChartView *m_cutSetProbChartView;
    
    QWidget *m_summaryTab;
    QTextEdit *m_detailedSummaryText;
    
    QPushButton *m_exportPdfButton;
    QPushButton *m_reAnalyzeButton;
    QPushButton *m_closeButton;
    QPushButton *m_runQualitativeButton;
};

#endif // QUANTITATIVEANALYSISDIALOG_H
