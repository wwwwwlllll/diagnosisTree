#include "qualitativeanalysisdialog.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QPrinter>
#include <QPainter>
#include <QPageLayout>
#include <QFont>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QMarginsF>
#include <QDebug>

QualitativeAnalysisDialog::QualitativeAnalysisDialog(QWidget *parent)
    : QDialog(parent)
    , m_project(nullptr)
    , m_mainLayout(nullptr)
    , m_tabWidget(nullptr)
    , m_summaryTab(nullptr)
    , m_summaryText(nullptr)
    , m_cutSetsTab(nullptr)
    , m_cutSetsTable(nullptr)
    , m_importanceTab(nullptr)
    , m_importanceTable(nullptr)
    , m_importanceChartView(nullptr)
    , m_importanceChartWidget(nullptr)
    , m_pathSetsTab(nullptr)
    , m_pathSetsTable(nullptr)
    , m_weakLinksTab(nullptr)
    , m_weakLinksText(nullptr)
    , m_weakLinksTable(nullptr)
    , m_insightsTab(nullptr)
    , m_insightsText(nullptr)
    , m_exportPdfButton(nullptr)
    , m_reAnalyzeButton(nullptr)
    , m_closeButton(nullptr)
    , m_totalEventsLabel(nullptr)
    , m_totalCutSetsLabel(nullptr)
    , m_minOrderLabel(nullptr)
    , m_maxOrderLabel(nullptr)
{
    setWindowTitle(tr("FTA Qualitative Analysis - 定性分析"));
    setMinimumSize(1000, 700);
    resize(1200, 800);
    
    createUi();
}

QualitativeAnalysisDialog::~QualitativeAnalysisDialog()
{
}

void QualitativeAnalysisDialog::setProjectAndAnalyze(const QSharedPointer<Project> &project)
{
    m_project = project;
    
    if (!m_project) {
        QMessageBox::warning(this, tr("Error"), tr("No valid project provided."));
        return;
    }
    
    m_analysisResult = m_analysisEngine.performAnalysis(m_project);
    
    updateAllDisplays();
}

QualitativeAnalysisResult QualitativeAnalysisDialog::analysisResult() const
{
    return m_analysisResult;
}

void QualitativeAnalysisDialog::createUi()
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setSpacing(10);
    m_mainLayout->setContentsMargins(15, 15, 15, 15);
    
    QHBoxLayout *statsLayout = new QHBoxLayout();
    
    m_totalEventsLabel = new QLabel(tr("总底事件数: -"));
    m_totalEventsLabel->setStyleSheet("font-weight: bold; font-size: 12px;");
    statsLayout->addWidget(m_totalEventsLabel);
    
    m_totalCutSetsLabel = new QLabel(tr("最小割集数: -"));
    m_totalCutSetsLabel->setStyleSheet("font-weight: bold; font-size: 12px;");
    statsLayout->addWidget(m_totalCutSetsLabel);
    
    m_minOrderLabel = new QLabel(tr("最小阶数: -"));
    m_minOrderLabel->setStyleSheet("font-weight: bold; font-size: 12px;");
    statsLayout->addWidget(m_minOrderLabel);
    
    m_maxOrderLabel = new QLabel(tr("最大阶数: -"));
    m_maxOrderLabel->setStyleSheet("font-weight: bold; font-size: 12px;");
    statsLayout->addWidget(m_maxOrderLabel);
    
    statsLayout->addStretch();
    
    m_mainLayout->addLayout(statsLayout);
    
    m_tabWidget = new QTabWidget(this);
    
    m_summaryTab = new QWidget();
    QVBoxLayout *summaryLayout = new QVBoxLayout(m_summaryTab);
    m_summaryText = new QTextEdit();
    m_summaryText->setReadOnly(true);
    m_summaryText->setStyleSheet("font-size: 12px;");
    summaryLayout->addWidget(m_summaryText);
    m_tabWidget->addTab(m_summaryTab, tr("执行摘要"));
    
    m_cutSetsTab = new QWidget();
    QVBoxLayout *cutSetsLayout = new QVBoxLayout(m_cutSetsTab);
    m_cutSetsTable = new QTableWidget();
    m_cutSetsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_cutSetsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_cutSetsTable->setAlternatingRowColors(true);
    cutSetsLayout->addWidget(m_cutSetsTable);
    m_tabWidget->addTab(m_cutSetsTab, tr("最小割集清单"));
    
    m_importanceTab = new QWidget();
    QVBoxLayout *importanceLayout = new QVBoxLayout(m_importanceTab);
    
    QSplitter *importanceSplitter = new QSplitter(Qt::Vertical);
    
    m_importanceTable = new QTableWidget();
    m_importanceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_importanceTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_importanceTable->setAlternatingRowColors(true);
    importanceSplitter->addWidget(m_importanceTable);
    
    m_importanceChartWidget = new QWidget();
    QVBoxLayout *chartLayout = new QVBoxLayout(m_importanceChartWidget);
    chartLayout->setContentsMargins(0, 0, 0, 0);
    
    QChart *chart = new QChart();
    chart->setTitle(tr("结构重要度排序"));
    m_importanceChartView = new QChartView(chart);
    m_importanceChartView->setRenderHint(QPainter::Antialiasing);
    chartLayout->addWidget(m_importanceChartView);
    
    importanceSplitter->addWidget(m_importanceChartWidget);
    importanceSplitter->setSizes(QList<int>() << 300 << 300);
    
    importanceLayout->addWidget(importanceSplitter);
    m_tabWidget->addTab(m_importanceTab, tr("结构重要度排序"));
    
    m_pathSetsTab = new QWidget();
    QVBoxLayout *pathSetsLayout = new QVBoxLayout(m_pathSetsTab);
    m_pathSetsTable = new QTableWidget();
    m_pathSetsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_pathSetsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_pathSetsTable->setAlternatingRowColors(true);
    pathSetsLayout->addWidget(m_pathSetsTable);
    m_tabWidget->addTab(m_pathSetsTab, tr("最小径集"));
    
    m_weakLinksTab = new QWidget();
    QVBoxLayout *weakLinksLayout = new QVBoxLayout(m_weakLinksTab);
    
    m_weakLinksTable = new QTableWidget();
    m_weakLinksTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_weakLinksTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_weakLinksTable->setAlternatingRowColors(true);
    weakLinksLayout->addWidget(m_weakLinksTable);
    
    m_weakLinksText = new QTextEdit();
    m_weakLinksText->setReadOnly(true);
    m_weakLinksText->setStyleSheet("font-size: 12px;");
    weakLinksLayout->addWidget(m_weakLinksText);
    
    m_tabWidget->addTab(m_weakLinksTab, tr("薄弱环节"));
    
    m_insightsTab = new QWidget();
    QVBoxLayout *insightsLayout = new QVBoxLayout(m_insightsTab);
    m_insightsText = new QTextEdit();
    m_insightsText->setReadOnly(true);
    m_insightsText->setStyleSheet("font-size: 12px;");
    insightsLayout->addWidget(m_insightsText);
    m_tabWidget->addTab(m_insightsTab, tr("深度洞察与建议"));
    
    m_mainLayout->addWidget(m_tabWidget, 1);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_exportPdfButton = new QPushButton(tr("导出PDF"));
    m_exportPdfButton->setToolTip(tr("Export analysis results to PDF document"));
    connect(m_exportPdfButton, &QPushButton::clicked, this, &QualitativeAnalysisDialog::onExportToPdf);
    buttonLayout->addWidget(m_exportPdfButton);
    
    m_reAnalyzeButton = new QPushButton(tr("重新分析"));
    m_reAnalyzeButton->setToolTip(tr("Re-run the qualitative analysis"));
    connect(m_reAnalyzeButton, &QPushButton::clicked, this, &QualitativeAnalysisDialog::onReAnalyze);
    buttonLayout->addWidget(m_reAnalyzeButton);
    
    buttonLayout->addStretch();
    
    m_closeButton = new QPushButton(tr("关闭"));
    connect(m_closeButton, &QPushButton::clicked, this, &QualitativeAnalysisDialog::onClose);
    buttonLayout->addWidget(m_closeButton);
    
    m_mainLayout->addLayout(buttonLayout);
    
    setLayout(m_mainLayout);
}

void QualitativeAnalysisDialog::updateAllDisplays()
{
    if (m_analysisResult.totalCutSets == 0) {
        QMessageBox::information(this, tr("Analysis Result"), 
            tr("No valid fault tree structure found. Please ensure:\n"
               "1. A top event is defined\n"
               "2. The top event has child events\n"
               "3. Basic events exist in the tree"));
        clearAllDisplays();
        return;
    }
    
    m_totalEventsLabel->setText(tr("总底事件数: %1").arg(m_analysisResult.totalBasicEvents));
    m_totalCutSetsLabel->setText(tr("最小割集数: %1").arg(m_analysisResult.totalCutSets));
    m_minOrderLabel->setText(tr("最小阶数: %1").arg(m_analysisResult.minCutSetOrder));
    m_maxOrderLabel->setText(tr("最大阶数: %1").arg(m_analysisResult.maxCutSetOrder));
    
    updateExecutiveSummary();
    updateMinimalCutSetsTable();
    updateImportanceTable();
    updateImportanceChart();
    updateMinimalPathSetsTable();
    updateWeakLinksDisplay();
    updateInsightsAndSuggestions();
}

void QualitativeAnalysisDialog::updateExecutiveSummary()
{
    QString summary;
    
    summary += QString("<h2>执行摘要</h2>\n\n");
    summary += QString("<p><strong>项目名称:</strong> %1</p>\n")
        .arg(m_project ? m_project->name() : "Unknown");
    if (m_project && !m_project->equipmentName().isEmpty()) {
        summary += QString("<p><strong>设备名称:</strong> %1</p>\n")
            .arg(m_project->equipmentName());
    }
    summary += QString("<p><strong>分析时间:</strong> %1</p>\n\n")
        .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    
    summary += QString("<h3>一、分析概况</h3>\n");
    summary += QString("<ul>\n");
    summary += QString("<li>总底事件数: <strong>%1</strong></li>\n")
        .arg(m_analysisResult.totalBasicEvents);
    summary += QString("<li>最小割集总数: <strong>%1</strong></li>\n")
        .arg(m_analysisResult.totalCutSets);
    summary += QString("<li>割集阶数范围: <strong>%1 - %2阶</strong></li>\n")
        .arg(m_analysisResult.minCutSetOrder)
        .arg(m_analysisResult.maxCutSetOrder);
    summary += QString("</ul>\n\n");
    
    int firstOrderCount = 0;
    int secondOrderCount = 0;
    for (const MinimalCutSet &cutSet : m_analysisResult.minimalCutSets) {
        if (cutSet.order == 1) firstOrderCount++;
        else if (cutSet.order == 2) secondOrderCount++;
    }
    
    summary += QString("<h3>二、关键发现</h3>\n");
    if (firstOrderCount > 0) {
        summary += QString("<p style='color: red; font-weight: bold;'>"
            "⚠ 发现 %1 个1阶割集（单点故障），风险等级：高</p>\n").arg(firstOrderCount);
        summary += QString("<p>这些事件单独发生即可导致顶事件发生，"
            "是系统中最薄弱的环节，需要优先处理。</p>\n");
    }
    
    if (secondOrderCount > 0) {
        summary += QString("<p style='color: orange; font-weight: bold;'>"
            "⚠ 发现 %1 个2阶割集，风险等级：中</p>\n").arg(secondOrderCount);
    }
    
    if (!m_analysisResult.importanceResults.isEmpty()) {
        summary += QString("<p><strong>最关键的3个底事件:</strong></p>\n");
        summary += QString("<ol>\n");
        int count = qMin(3, m_analysisResult.importanceResults.size());
        for (int i = 0; i < count; ++i) {
            const StructuralImportanceResult &result = m_analysisResult.importanceResults[i];
            summary += QString("<li>%1 (重要度分值: %2, 出现次数: %3)</li>\n")
                .arg(result.eventName)
                .arg(result.importanceScore, 0, 'f', 2)
                .arg(result.occurrenceCount);
        }
        summary += QString("</ol>\n\n");
    }
    
    if (!m_analysisResult.minimalPathSets.isEmpty()) {
        summary += QString("<h3>三、系统可靠性保障</h3>\n");
        summary += QString("<p>共发现 %1 个最小径集。</p>\n")
            .arg(m_analysisResult.minimalPathSets.size());
        summary += QString("<p>最小径集代表了保证顶事件不发生的最小事件组合。"
            "阶数越小的径集越容易实现，是系统可靠性保障的关键路径。</p>\n\n");
    }
    
    if (!m_analysisResult.weakLinks.isEmpty()) {
        summary += QString("<h3>四、薄弱环节识别</h3>\n");
        summary += QString("<p>识别出 %1 个关键薄弱环节，建议优先关注。</p>\n\n")
            .arg(m_analysisResult.weakLinks.size());
    }
    
    m_summaryText->setHtml(summary);
}

void QualitativeAnalysisDialog::updateMinimalCutSetsTable()
{
    m_cutSetsTable->clear();
    m_cutSetsTable->setColumnCount(4);
    m_cutSetsTable->setRowCount(m_analysisResult.minimalCutSets.size());
    
    QStringList headers;
    headers << tr("阶数") << tr("包含的底事件") << tr("风险等级") << tr("备注");
    m_cutSetsTable->setHorizontalHeaderLabels(headers);
    
    for (int i = 0; i < m_analysisResult.minimalCutSets.size(); ++i) {
        const MinimalCutSet &cutSet = m_analysisResult.minimalCutSets[i];
        
        QTableWidgetItem *orderItem = new QTableWidgetItem(QString::number(cutSet.order));
        orderItem->setTextAlignment(Qt::AlignCenter);
        m_cutSetsTable->setItem(i, 0, orderItem);
        
        QString eventsText = cutSet.basicEventNames.join("、");
        QTableWidgetItem *eventsItem = new QTableWidgetItem(eventsText);
        m_cutSetsTable->setItem(i, 1, eventsItem);
        
        QTableWidgetItem *riskItem = new QTableWidgetItem(cutSet.riskLevel);
        riskItem->setTextAlignment(Qt::AlignCenter);
        
        if (cutSet.riskLevel == "高") {
            riskItem->setBackground(QBrush(QColor(255, 200, 200)));
            riskItem->setForeground(QBrush(QColor(150, 0, 0)));
        } else if (cutSet.riskLevel == "中") {
            riskItem->setBackground(QBrush(QColor(255, 240, 200)));
            riskItem->setForeground(QBrush(QColor(150, 100, 0)));
        } else {
            riskItem->setBackground(QBrush(QColor(200, 255, 200)));
            riskItem->setForeground(QBrush(QColor(0, 100, 0)));
        }
        m_cutSetsTable->setItem(i, 2, riskItem);
        
        QTableWidgetItem *remarkItem = new QTableWidgetItem(cutSet.remarks);
        m_cutSetsTable->setItem(i, 3, remarkItem);
    }
    
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    m_cutSetsTable->resizeRowsToContents();
}

void QualitativeAnalysisDialog::updateImportanceTable()
{
    m_importanceTable->clear();
    m_importanceTable->setColumnCount(5);
    m_importanceTable->setRowCount(m_analysisResult.importanceResults.size());
    
    QStringList headers;
    headers << tr("排名") << tr("底事件名称") << tr("结构重要度系数") 
            << tr("出现次数") << tr("重要性归因分析");
    m_importanceTable->setHorizontalHeaderLabels(headers);
    
    for (int i = 0; i < m_analysisResult.importanceResults.size(); ++i) {
        const StructuralImportanceResult &result = m_analysisResult.importanceResults[i];
        
        QTableWidgetItem *rankItem = new QTableWidgetItem(QString::number(result.rank));
        rankItem->setTextAlignment(Qt::AlignCenter);
        if (result.rank <= 3) {
            rankItem->setBackground(QBrush(QColor(255, 240, 200)));
            rankItem->setFont(QFont("", -1, QFont::Bold));
        }
        m_importanceTable->setItem(i, 0, rankItem);
        
        QTableWidgetItem *nameItem = new QTableWidgetItem(result.eventName);
        m_importanceTable->setItem(i, 1, nameItem);
        
        QTableWidgetItem *scoreItem = new QTableWidgetItem(
            QString::number(result.importanceScore, 'f', 3));
        scoreItem->setTextAlignment(Qt::AlignCenter);
        m_importanceTable->setItem(i, 2, scoreItem);
        
        QTableWidgetItem *countItem = new QTableWidgetItem(
            QString::number(result.occurrenceCount));
        countItem->setTextAlignment(Qt::AlignCenter);
        m_importanceTable->setItem(i, 3, countItem);
        
        QTableWidgetItem *attributionItem = new QTableWidgetItem(result.attributionAnalysis);
        m_importanceTable->setItem(i, 4, attributionItem);
    }
    
    m_importanceTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    m_importanceTable->resizeRowsToContents();
}

void QualitativeAnalysisDialog::updateImportanceChart()
{
    if (m_analysisResult.importanceResults.isEmpty()) {
        return;
    }
    
    QChart *chart = m_importanceChartView->chart();
    chart->removeAllSeries();
    
    QList<QAbstractAxis *> axes = chart->axes();
    for (QAbstractAxis *axis : axes) {
        chart->removeAxis(axis);
        delete axis;
    }
    
    int displayCount = qMin(10, m_analysisResult.importanceResults.size());
    if (displayCount == 0) return;
    
    QHorizontalBarSeries *series = new QHorizontalBarSeries();
    
    QBarSet *barSet = new QBarSet(tr("重要度分值"));
    QList<QColor> colors;
    colors << QColor(255, 100, 100) << QColor(255, 150, 100) 
           << QColor(255, 200, 100) << QColor(255, 220, 100)
           << QColor(200, 255, 150) << QColor(150, 255, 150)
           << QColor(100, 200, 255) << QColor(100, 150, 255)
           << QColor(150, 100, 255) << QColor(200, 100, 255);
    
    QStringList categories;
    
    for (int i = displayCount - 1; i >= 0; --i) {
        const StructuralImportanceResult &result = m_analysisResult.importanceResults[i];
        *barSet << result.importanceScore;
        categories << QString("#%1 %2").arg(result.rank).arg(result.eventName);
    }
    
    series->append(barSet);
    chart->addSeries(series);
    
    QBarCategoryAxis *axisY = new QBarCategoryAxis();
    axisY->append(categories);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    
    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText(tr("结构重要度系数"));
    axisX->setLabelFormat("%.2f");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    
    chart->setTitle(tr("Top %1 底事件结构重要度排序").arg(displayCount));
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    
    m_importanceChartView->setChart(chart);
}

void QualitativeAnalysisDialog::updateMinimalPathSetsTable()
{
    m_pathSetsTable->clear();
    m_pathSetsTable->setColumnCount(3);
    m_pathSetsTable->setRowCount(m_analysisResult.minimalPathSets.size());
    
    QStringList headers;
    headers << tr("阶数") << tr("包含的底事件") << tr("描述");
    m_pathSetsTable->setHorizontalHeaderLabels(headers);
    
    for (int i = 0; i < m_analysisResult.minimalPathSets.size(); ++i) {
        const MinimalPathSet &pathSet = m_analysisResult.minimalPathSets[i];
        
        QTableWidgetItem *orderItem = new QTableWidgetItem(QString::number(pathSet.order));
        orderItem->setTextAlignment(Qt::AlignCenter);
        m_pathSetsTable->setItem(i, 0, orderItem);
        
        QString eventsText = pathSet.basicEventNames.join("、");
        QTableWidgetItem *eventsItem = new QTableWidgetItem(eventsText);
        m_pathSetsTable->setItem(i, 1, eventsItem);
        
        QTableWidgetItem *descItem = new QTableWidgetItem(pathSet.description);
        m_pathSetsTable->setItem(i, 2, descItem);
    }
    
    m_pathSetsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_pathSetsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_pathSetsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_pathSetsTable->resizeRowsToContents();
}

void QualitativeAnalysisDialog::updateWeakLinksDisplay()
{
    m_weakLinksTable->clear();
    m_weakLinksTable->setColumnCount(4);
    m_weakLinksTable->setRowCount(m_analysisResult.weakLinks.size());
    
    QStringList headers;
    headers << tr("风险等级") << tr("事件名称") << tr("重要度分值") << tr("改进建议");
    m_weakLinksTable->setHorizontalHeaderLabels(headers);
    
    for (int i = 0; i < m_analysisResult.weakLinks.size(); ++i) {
        const WeakLinkInfo &info = m_analysisResult.weakLinks[i];
        
        QTableWidgetItem *riskItem = new QTableWidgetItem(info.riskLevel);
        riskItem->setTextAlignment(Qt::AlignCenter);
        
        if (info.riskLevel == "高") {
            riskItem->setBackground(QBrush(QColor(255, 100, 100)));
            riskItem->setForeground(QBrush(Qt::white));
            riskItem->setFont(QFont("", -1, QFont::Bold));
        } else if (info.riskLevel == "中") {
            riskItem->setBackground(QBrush(QColor(255, 200, 100)));
            riskItem->setForeground(QBrush(QColor(100, 50, 0)));
        } else {
            riskItem->setBackground(QBrush(QColor(150, 255, 150)));
        }
        m_weakLinksTable->setItem(i, 0, riskItem);
        
        QTableWidgetItem *nameItem = new QTableWidgetItem(info.eventName);
        m_weakLinksTable->setItem(i, 1, nameItem);
        
        QTableWidgetItem *scoreItem = new QTableWidgetItem(
            QString::number(info.importanceScore, 'f', 3));
        scoreItem->setTextAlignment(Qt::AlignCenter);
        m_weakLinksTable->setItem(i, 2, scoreItem);
        
        QTableWidgetItem *suggestionItem = new QTableWidgetItem(info.suggestion);
        m_weakLinksTable->setItem(i, 3, suggestionItem);
    }
    
    m_weakLinksTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_weakLinksTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_weakLinksTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_weakLinksTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    m_weakLinksTable->resizeRowsToContents();
    
    QString text;
    text += QString("<h2>薄弱环节分析</h2>\n\n");
    
    if (m_analysisResult.weakLinks.isEmpty()) {
        text += QString("<p>未识别到明显的薄弱环节。</p>\n");
    } else {
        text += QString("<p>系统中识别出 <strong>%1</strong> 个关键薄弱环节。</p>\n\n")
            .arg(m_analysisResult.weakLinks.size());
        
        int highRiskCount = 0;
        for (const WeakLinkInfo &info : m_analysisResult.weakLinks) {
            if (info.riskLevel == "高") highRiskCount++;
        }
        
        if (highRiskCount > 0) {
            text += QString("<h3 style='color: red;'>高风险薄弱环节 (%1个)</h3>\n")
                .arg(highRiskCount);
            text += QString("<p>这些事件为单点故障源（1阶割集），单独发生即可导致顶事件。"
                "建议立即采取措施：</p>\n");
            text += QString("<ul>\n");
            for (const WeakLinkInfo &info : m_analysisResult.weakLinks) {
                if (info.riskLevel == "高") {
                    text += QString("<li><strong>%1</strong>: 考虑增加冗余设计、提高可靠性等级</li>\n")
                        .arg(info.eventName);
                }
            }
            text += QString("</ul>\n\n");
        }
    }
    
    m_weakLinksText->setHtml(text);
}

void QualitativeAnalysisDialog::updateInsightsAndSuggestions()
{
    QString text;
    
    text += QString("<h1>深度洞察与改进建议</h1>\n\n");
    
    text += QString("<h2>一、系统脆弱性分析</h2>\n");
    
    if (m_analysisResult.minCutSetOrder == 1) {
        text += QString("<p style='color: red; font-size: 14px; font-weight: bold;'>"
            "⚠ 系统存在单点故障风险！</p>\n");
        text += QString("<p>最小割集阶数为1，说明存在至少一个底事件，"
            "其单独发生即可导致顶事件发生。这是系统设计中的重大隐患。</p>\n");
        text += QString("<p><strong>建议措施：</strong></p>\n");
        text += QString("<ol>\n");
        text += QString("<li>对所有1阶割集中的事件进行冗余设计</li>\n");
        text += QString("<li>提高这些关键部件的可靠性等级</li>\n");
        text += QString("<li>增加实时监测和报警功能</li>\n");
        text += QString("<li>制定专项维护计划，增加检测频率</li>\n");
        text += QString("</ol>\n\n");
    } else {
        text += QString("<p>系统无单点故障，最小割集阶数为 %1，"
            "表明系统具有一定的容错能力。</p>\n\n")
            .arg(m_analysisResult.minCutSetOrder);
    }
    
    text += QString("<h2>二、关键事件识别</h2>\n");
    
    if (!m_analysisResult.importanceResults.isEmpty()) {
        text += QString("<p>基于结构重要度分析，以下事件对顶事件的影响最大：</p>\n");
        text += QString("<table border='1' cellpadding='5' cellspacing='0'>\n");
        text += QString("<tr bgcolor='#e0e0e0'>"
            "<th>排名</th><th>事件名称</th><th>重要度分值</th><th>出现次数</th></tr>\n");
        
        int count = qMin(5, m_analysisResult.importanceResults.size());
        for (int i = 0; i < count; ++i) {
            const StructuralImportanceResult &result = m_analysisResult.importanceResults[i];
            QString bgColor = (i < 3) ? "#fff0f0" : "#ffffff";
            text += QString("<tr bgcolor='%1'>"
                "<td align='center'>%2</td><td>%3</td>"
                "<td align='center'>%4</td><td align='center'>%5</td></tr>\n")
                .arg(bgColor)
                .arg(result.rank)
                .arg(result.eventName)
                .arg(result.importanceScore, 0, 'f', 3)
                .arg(result.occurrenceCount);
        }
        text += QString("</table>\n\n");
    }
    
    text += QString("<h2>三、可靠性提升建议</h2>\n");
    
    if (!m_analysisResult.minimalPathSets.isEmpty()) {
        text += QString("<p>基于最小径集分析，系统共有 %1 条保障路径。"
            "以下是优化建议：</p>\n")
            .arg(m_analysisResult.minimalPathSets.size());
        
        text += QString("<ol>\n");
        for (int i = 0; i < qMin(3, m_analysisResult.minimalPathSets.size()); ++i) {
            const MinimalPathSet &pathSet = m_analysisResult.minimalPathSets[i];
            text += QString("<li><strong>路径 %1 (%2阶)</strong>: 确保 %3 正常工作\n")
                .arg(i + 1)
                .arg(pathSet.order)
                .arg(pathSet.basicEventNames.join(" 和 "));
            text += QString("   - 这是一条 %1阶保障路径，需要同时保证这些事件正常\n")
                .arg(pathSet.order);
            text += QString("   - 建议：对这些事件进行定期维护和状态监测</li>\n");
        }
        text += QString("</ol>\n\n");
    }
    
    text += QString("<h2>四、维护策略建议</h2>\n");
    text += QString("<h3>4.1 预防性维护</h3>\n");
    text += QString("<ul>\n");
    text += QString("<li>对高风险事件（1阶割集）：增加检测频率，建议缩短维护周期</li>\n");
    text += QString("<li>对高重要度事件：制定专项维护计划，优先保障</li>\n");
    text += QString("<li>建立状态监测系统，实时跟踪关键部件运行状态</li>\n");
    text += QString("</ul>\n");
    
    text += QString("<h3>4.2 备件管理</h3>\n");
    text += QString("<ul>\n");
    text += QString("<li>关键部件（高重要度事件）：保持合理的备件库存</li>\n");
    text += QString("<li>建立供应商快速响应机制</li>\n");
    text += QString("</ul>\n");
    
    text += QString("<h3>4.3 人员培训</h3>\n");
    text += QString("<ul>\n");
    text += QString("<li>让维护人员了解系统的薄弱环节</li>\n");
    text += QString("<li>培训故障诊断和快速修复技能</li>\n");
    text += QString("</ul>\n\n");
    
    text += QString("<h2>五、总结</h2>\n");
    text += QString("<p>本次定性分析完成了以下工作：</p>\n");
    text += QString("<ul>\n");
    text += QString("<li>识别出 %1 个最小割集</li>\n").arg(m_analysisResult.totalCutSets);
    text += QString("<li>计算了 %1 个底事件的结构重要度</li>\n")
        .arg(m_analysisResult.importanceResults.size());
    text += QString("<li>发现 %1 个最小径集</li>\n").arg(m_analysisResult.minimalPathSets.size());
    text += QString("<li>识别出 %1 个关键薄弱环节</li>\n").arg(m_analysisResult.weakLinks.size());
    text += QString("</ul>\n");
    text += QString("<p>建议根据以上分析结果，制定针对性的可靠性提升计划，"
        "优先处理高风险薄弱环节，持续优化系统设计和维护策略。</p>\n");
    
    m_insightsText->setHtml(text);
}

void QualitativeAnalysisDialog::clearAllDisplays()
{
    m_totalEventsLabel->setText(tr("总底事件数: -"));
    m_totalCutSetsLabel->setText(tr("最小割集数: -"));
    m_minOrderLabel->setText(tr("最小阶数: -"));
    m_maxOrderLabel->setText(tr("最大阶数: -"));
    
    m_summaryText->clear();
    m_cutSetsTable->clear();
    m_cutSetsTable->setRowCount(0);
    m_importanceTable->clear();
    m_importanceTable->setRowCount(0);
    m_pathSetsTable->clear();
    m_pathSetsTable->setRowCount(0);
    m_weakLinksTable->clear();
    m_weakLinksTable->setRowCount(0);
    m_weakLinksText->clear();
    m_insightsText->clear();
    
    if (m_importanceChartView) {
        QChart *chart = m_importanceChartView->chart();
        chart->removeAllSeries();
        chart->setTitle(tr("结构重要度排序"));
    }
}

void QualitativeAnalysisDialog::onExportToPdf()
{
    if (m_analysisResult.totalCutSets == 0) {
        QMessageBox::information(this, tr("Information"), 
            tr("No analysis results to export."));
        return;
    }
    
    QString defaultFileName = QString("FTA_Qualitative_Analysis_%1.pdf")
        .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));
    
    QString filePath = QFileDialog::getSaveFileName(
        this,
        tr("Export to PDF"),
        defaultFileName,
        tr("PDF Files (*.pdf)")
    );
    
    if (filePath.isEmpty()) {
        return;
    }
    
    if (!filePath.toLower().endsWith(".pdf")) {
        filePath += ".pdf";
    }
    
    if (generatePdf(filePath)) {
        QMessageBox::information(this, tr("Success"), 
            tr("PDF exported successfully:\n%1").arg(filePath));
    } else {
        QMessageBox::critical(this, tr("Error"), 
            tr("Failed to export PDF. Please check file permissions."));
    }
}

bool QualitativeAnalysisDialog::generatePdf(const QString &filePath)
{
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);
    printer.setPageSize(QPrinter::A4);
    printer.setPageOrientation(QPageLayout::Portrait);
    printer.setPageMargins(QMarginsF(20, 25, 20, 20), QPageLayout::Millimeter);
    
    QPainter painter;
    if (!painter.begin(&printer)) {
        return false;
    }
    
    int pageWidth = printer.width();
    int pageHeight = printer.height();
    
    double mmToPx = pageWidth / 170.0;
    
    int marginX = static_cast<int>(20 * mmToPx);
    int marginY = static_cast<int>(25 * mmToPx);
    int contentWidth = pageWidth - 2 * marginX;
    int currentY = marginY;
    
    QFont titleFont("Microsoft YaHei", static_cast<int>(16 * mmToPx / 3.0), QFont::Bold);
    QFont sectionFont("Microsoft YaHei", static_cast<int>(12 * mmToPx / 3.0), QFont::Bold);
    QFont subsectionFont("Microsoft YaHei", static_cast<int>(11 * mmToPx / 3.0), QFont::Bold);
    QFont normalFont("Microsoft YaHei", static_cast<int>(10 * mmToPx / 3.0));
    QFont smallFont("Microsoft YaHei", static_cast<int>(9 * mmToPx / 3.0));
    QFont tableHeaderFont("Microsoft YaHei", static_cast<int>(9 * mmToPx / 3.0), QFont::Bold);
    
    int lineHeight = static_cast<int>(8 * mmToPx);
    int sectionSpacing = static_cast<int>(5 * mmToPx);
    int tableRowHeight = static_cast<int>(8 * mmToPx);
    int chartBarHeight = static_cast<int>(7 * mmToPx);
    int chartBarSpacing = static_cast<int>(3 * mmToPx);
    
    auto checkPageBreak = [&](int requiredHeight) {
        if (currentY + requiredHeight > pageHeight - marginY - static_cast<int>(15 * mmToPx)) {
            printer.newPage();
            currentY = marginY;
            return true;
        }
        return false;
    };
    
    auto drawSectionTitle = [&](const QString &title) {
        checkPageBreak(static_cast<int>(15 * mmToPx));
        painter.setFont(sectionFont);
        painter.setPen(QPen(QColor(0, 80, 160), static_cast<int>(0.5 * mmToPx)));
        
        int titleHeight = static_cast<int>(10 * mmToPx);
        painter.drawText(marginX, currentY, contentWidth, titleHeight, 
            Qt::AlignLeft | Qt::AlignVCenter, title);
        currentY += titleHeight + sectionSpacing;
        
        painter.setPen(QPen(QColor(200, 200, 200), static_cast<int>(0.2 * mmToPx)));
        painter.drawLine(marginX, currentY, marginX + contentWidth, currentY);
        currentY += static_cast<int>(2 * mmToPx);
        
        painter.setPen(QPen(Qt::black, 1));
        painter.setFont(normalFont);
    };
    
    auto drawSubsectionTitle = [&](const QString &title) {
        checkPageBreak(static_cast<int>(12 * mmToPx));
        painter.setFont(subsectionFont);
        painter.setPen(QPen(QColor(60, 60, 60), 1));
        
        int titleHeight = static_cast<int>(8 * mmToPx);
        painter.drawText(marginX + static_cast<int>(5 * mmToPx), currentY, 
            contentWidth - static_cast<int>(5 * mmToPx), titleHeight, 
            Qt::AlignLeft | Qt::AlignVCenter, title);
        currentY += titleHeight + static_cast<int>(3 * mmToPx);
        
        painter.setPen(QPen(Qt::black, 1));
        painter.setFont(normalFont);
    };
    
    auto drawParagraph = [&](const QString &text, int indentPx = 0) {
        checkPageBreak(static_cast<int>(15 * mmToPx));
        painter.setFont(normalFont);
        
        QRect textRect(marginX + indentPx, currentY, contentWidth - indentPx, 
            static_cast<int>(50 * mmToPx));
        QRect boundingRect = painter.boundingRect(textRect, 
            Qt::TextWordWrap | Qt::AlignLeft, text);
        painter.drawText(boundingRect, Qt::TextWordWrap | Qt::AlignLeft, text);
        currentY = boundingRect.bottom() + lineHeight / 2;
    };
    
    auto drawTableRow = [&](int y, const QList<int> &colWidths, 
        const QStringList &texts, bool isHeader = false, 
        const QList<QColor> &textColors = QList<QColor>()) {
        
        int x = marginX;
        for (int i = 0; i < colWidths.size(); ++i) {
            int width = colWidths[i];
            
            if (isHeader) {
                painter.setBrush(QBrush(QColor(220, 230, 240)));
            } else if (i == 0 && !isHeader) {
                if ((y - currentY) / tableRowHeight % 2 == 0) {
                    painter.setBrush(QBrush(QColor(248, 248, 248)));
                } else {
                    painter.setBrush(Qt::NoBrush);
                }
            }
            
            painter.setPen(QPen(Qt::black, static_cast<int>(0.1 * mmToPx)));
            painter.drawRect(x, y, width, tableRowHeight);
            painter.setBrush(Qt::NoBrush);
            
            if (i < texts.size()) {
                if (isHeader) {
                    painter.setFont(tableHeaderFont);
                } else {
                    painter.setFont(normalFont);
                }
                
                if (i < textColors.size() && textColors[i].isValid()) {
                    painter.setPen(QPen(textColors[i], 1));
                } else {
                    painter.setPen(QPen(Qt::black, 1));
                }
                
                int alignment = Qt::AlignVCenter;
                if (i == 0 || i == 2 || i == 3) {
                    alignment |= Qt::AlignHCenter;
                } else {
                    alignment |= Qt::AlignLeft;
                }
                
                int padding = static_cast<int>(1 * mmToPx);
                painter.drawText(x + padding, y, width - 2 * padding, tableRowHeight, 
                    alignment | Qt::TextSingleLine, texts[i]);
            }
            
            x += width;
        }
    };
    
    painter.setFont(titleFont);
    painter.setPen(QPen(QColor(0, 50, 100), 2));
    
    int titleHeight = static_cast<int>(15 * mmToPx);
    painter.drawText(marginX, currentY, contentWidth, titleHeight, 
        Qt::AlignCenter | Qt::AlignVCenter, 
        tr("FTA 定性分析报告"));
    currentY += titleHeight + static_cast<int>(3 * mmToPx);
    
    painter.setPen(QPen(QColor(180, 180, 180), static_cast<int>(0.3 * mmToPx)));
    painter.drawLine(marginX, currentY, marginX + contentWidth, currentY);
    currentY += static_cast<int>(5 * mmToPx);
    
    painter.setFont(smallFont);
    painter.setPen(QPen(QColor(100, 100, 100), 1));
    
    QString dateText = tr("生成时间: %1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    painter.drawText(marginX, currentY, contentWidth, lineHeight, 
        Qt::AlignRight, dateText);
    currentY += lineHeight;
    
    if (m_project) {
        painter.setFont(normalFont);
        painter.setPen(QPen(Qt::black, 1));
        
        QString projectText = tr("项目名称: %1").arg(m_project->name());
        painter.drawText(marginX, currentY, contentWidth, lineHeight, 
            Qt::AlignLeft, projectText);
        currentY += lineHeight;
        
        if (!m_project->equipmentName().isEmpty()) {
            QString equipText = tr("设备名称: %1").arg(m_project->equipmentName());
            painter.drawText(marginX, currentY, contentWidth, lineHeight, 
                Qt::AlignLeft, equipText);
            currentY += lineHeight;
        }
    }
    
    currentY += static_cast<int>(5 * mmToPx);
    painter.setPen(QPen(QColor(180, 180, 180), static_cast<int>(0.3 * mmToPx)));
    painter.drawLine(marginX, currentY, marginX + contentWidth, currentY);
    currentY += static_cast<int>(8 * mmToPx);
    
    drawSectionTitle(tr("一、执行摘要"));
    
    QString summaryText = QString(
        "本次分析对故障树进行了全面的定性分析，主要结果如下：\n"
        "• 总底事件数: %1\n"
        "• 最小割集总数: %2\n"
        "• 割集阶数范围: %3 - %4阶\n"
        "• 识别薄弱环节: %5个")
        .arg(m_analysisResult.totalBasicEvents)
        .arg(m_analysisResult.totalCutSets)
        .arg(m_analysisResult.minCutSetOrder)
        .arg(m_analysisResult.maxCutSetOrder)
        .arg(m_analysisResult.weakLinks.size());
    
    drawParagraph(summaryText);
    
    int firstOrderCount = 0;
    for (const MinimalCutSet &cutSet : m_analysisResult.minimalCutSets) {
        if (cutSet.order == 1) firstOrderCount++;
    }
    
    if (firstOrderCount > 0) {
        QString warning = QString(
            "⚠ 重要警告: 发现 %1 个1阶割集（单点故障）！"
            "这些事件单独发生即可导致顶事件，需要立即关注。")
            .arg(firstOrderCount);
        
        painter.setPen(QPen(QColor(200, 0, 0), 1));
        drawParagraph(warning);
        painter.setPen(QPen(Qt::black, 1));
    }
    
    drawSectionTitle(tr("二、最小割集清单"));
    
    drawParagraph(
        "最小割集是导致顶事件发生的最小底事件集合。"
        "阶数越小，风险越高。1阶割集表示单点故障，风险等级为高。");
    
    checkPageBreak(static_cast<int>(30 * mmToPx));
    
    QList<int> colWidths;
    int col1 = static_cast<int>(15 * mmToPx);
    int col2 = static_cast<int>(70 * mmToPx);
    int col3 = static_cast<int>(20 * mmToPx);
    int col4 = static_cast<int>(65 * mmToPx);
    colWidths << col1 << col2 << col3 << col4;
    
    QStringList headerTexts;
    headerTexts << tr("阶数") << tr("包含的底事件") << tr("风险等级") << tr("备注");
    drawTableRow(currentY, colWidths, headerTexts, true);
    currentY += tableRowHeight;
    
    int displayCount = qMin(20, m_analysisResult.minimalCutSets.size());
    for (int i = 0; i < displayCount; ++i) {
        const MinimalCutSet &cutSet = m_analysisResult.minimalCutSets[i];
        
        if (checkPageBreak(tableRowHeight + static_cast<int>(5 * mmToPx))) {
            drawTableRow(currentY, colWidths, headerTexts, true);
            currentY += tableRowHeight;
        }
        
        QStringList rowTexts;
        rowTexts << QString::number(cutSet.order);
        rowTexts << cutSet.basicEventNames.join("、");
        rowTexts << cutSet.riskLevel;
        rowTexts << (cutSet.order <= 2 ? cutSet.remarks : "");
        
        QList<QColor> textColors;
        textColors << QColor();
        textColors << QColor();
        if (cutSet.riskLevel == "高") {
            textColors << QColor(200, 0, 0);
        } else if (cutSet.riskLevel == "中") {
            textColors << QColor(200, 150, 0);
        } else {
            textColors << QColor(0, 150, 0);
        }
        textColors << QColor();
        
        drawTableRow(currentY, colWidths, rowTexts, false, textColors);
        currentY += tableRowHeight;
    }
    
    if (m_analysisResult.minimalCutSets.size() > 20) {
        currentY += lineHeight;
        drawParagraph(QString("... 还有 %1 个割集未显示，请查看软件界面获取完整列表。")
            .arg(m_analysisResult.minimalCutSets.size() - 20));
    }
    
    drawSectionTitle(tr("三、结构重要度排序"));
    
    drawParagraph(
        "结构重要度基于最小割集计算，反映了各底事件对顶事件的影响程度。"
        "阶数越小、出现频率越高的事件，重要度越高。综合分值 = Σ(1/阶数)");
    
    if (!m_analysisResult.importanceResults.isEmpty()) {
        checkPageBreak(static_cast<int>(80 * mmToPx));
        
        int barCount = qMin(8, m_analysisResult.importanceResults.size());
        double maxScore = 0;
        for (int i = 0; i < barCount; ++i) {
            if (m_analysisResult.importanceResults[i].importanceScore > maxScore) {
                maxScore = m_analysisResult.importanceResults[i].importanceScore;
            }
        }
        if (maxScore < 0.1) maxScore = 1.0;
        
        int chartTop = currentY;
        int chartTitleHeight = static_cast<int>(10 * mmToPx);
        int labelWidth = static_cast<int>(35 * mmToPx);
        int valueWidth = static_cast<int>(15 * mmToPx);
        int barAreaWidth = contentWidth - labelWidth - valueWidth - static_cast<int>(5 * mmToPx);
        
        painter.setFont(subsectionFont);
        painter.setPen(QPen(Qt::black, 1));
        painter.drawText(marginX, chartTop, contentWidth, chartTitleHeight, 
            Qt::AlignCenter, tr("Top %1 底事件结构重要度分布").arg(barCount));
        
        currentY = chartTop + chartTitleHeight + static_cast<int>(3 * mmToPx);
        
        painter.setFont(normalFont);
        for (int i = 0; i < barCount; ++i) {
            const StructuralImportanceResult &result = m_analysisResult.importanceResults[i];
            int barY = currentY + i * (chartBarHeight + chartBarSpacing);
            
            QString label = QString("#%1 %2").arg(result.rank).arg(result.eventName);
            painter.setPen(QPen(Qt::black, 1));
            painter.drawText(marginX, barY, labelWidth - static_cast<int>(2 * mmToPx), chartBarHeight, 
                Qt::AlignRight | Qt::AlignVCenter, label);
            
            double ratio = result.importanceScore / maxScore;
            int barLength = static_cast<int>(ratio * barAreaWidth);
            
            QColor barColor;
            if (result.rank == 1) barColor = QColor(255, 100, 100);
            else if (result.rank == 2) barColor = QColor(255, 150, 100);
            else if (result.rank == 3) barColor = QColor(255, 200, 100);
            else barColor = QColor(150, 200, 255);
            
            painter.setBrush(QBrush(barColor));
            painter.setPen(QPen(Qt::black, static_cast<int>(0.1 * mmToPx)));
            painter.drawRect(marginX + labelWidth, barY, barLength, chartBarHeight);
            
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(Qt::black, 1));
            painter.drawText(marginX + labelWidth + barAreaWidth + static_cast<int>(2 * mmToPx), 
                barY, valueWidth, chartBarHeight, 
                Qt::AlignLeft | Qt::AlignVCenter, 
                QString::number(result.importanceScore, 'f', 2));
        }
        
        currentY = currentY + barCount * (chartBarHeight + chartBarSpacing) + static_cast<int>(8 * mmToPx);
    }
    
    drawSectionTitle(tr("四、薄弱环节与改进建议"));
    
    if (!m_analysisResult.weakLinks.isEmpty()) {
        int highRiskCount = 0;
        for (const WeakLinkInfo &info : m_analysisResult.weakLinks) {
            if (info.riskLevel == "高") highRiskCount++;
        }
        
        if (highRiskCount > 0) {
            drawSubsectionTitle(tr("4.1 高风险薄弱环节"));
            
            for (const WeakLinkInfo &info : m_analysisResult.weakLinks) {
                if (info.riskLevel == "高") {
                    QString itemText = QString("• %1 (重要度: %2)\n  建议: %3")
                        .arg(info.eventName)
                        .arg(info.importanceScore, 0, 'f', 2)
                        .arg(info.suggestion);
                    
                    painter.setPen(QPen(QColor(200, 0, 0), 1));
                    drawParagraph(itemText, static_cast<int>(5 * mmToPx));
                    painter.setPen(QPen(Qt::black, 1));
                }
            }
        }
        
        drawSubsectionTitle(tr("4.2 通用改进建议"));
        
        QString suggestions = 
            "基于本次定性分析结果，提出以下改进建议：\n\n"
            "1. 高优先级（立即处理）：\n"
            "   • 对所有1阶割集中的事件增加冗余设计\n"
            "   • 提高关键部件的可靠性等级\n"
            "   • 增加实时监测和报警功能\n\n"
            "2. 中优先级（短期计划）：\n"
            "   • 优化维护策略，增加关键部件检测频率\n"
            "   • 建立备件库存，确保快速更换\n"
            "   • 培训维护人员，提高故障诊断能力\n\n"
            "3. 长期优化：\n"
            "   • 基于最小径集优化系统架构\n"
            "   • 考虑引入故障预测和健康管理(PHM)系统\n"
            "   • 建立持续改进机制，定期进行FTA分析";
        
        drawParagraph(suggestions);
    } else {
        drawParagraph("未识别到明显的薄弱环节，系统整体可靠性较好。");
    }
    
    checkPageBreak(static_cast<int>(20 * mmToPx));
    
    currentY = pageHeight - marginY - static_cast<int>(15 * mmToPx);
    painter.setPen(QPen(QColor(150, 150, 150), 1));
    painter.setFont(smallFont);
    painter.drawText(marginX, currentY, contentWidth, lineHeight, 
        Qt::AlignCenter, 
        tr("本报告由 FTA Diagnosis Tree 系统自动生成"));
    
    painter.end();
    return true;
}

void QualitativeAnalysisDialog::onReAnalyze()
{
    if (!m_project) {
        QMessageBox::warning(this, tr("Error"), tr("No project to analyze."));
        return;
    }
    
    m_analysisResult = m_analysisEngine.performAnalysis(m_project);
    updateAllDisplays();
    
    QMessageBox::information(this, tr("Success"), tr("Analysis completed successfully."));
}

void QualitativeAnalysisDialog::onClose()
{
    accept();
}
