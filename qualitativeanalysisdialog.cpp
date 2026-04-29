#include "qualitativeanalysisdialog.h"
#include <QHeaderView>
#include <QFileDialog>
#include <QPainter>
#include <QPdfWriter>
#include <QMessageBox>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarSeries>
#include <QtCharts/QChart>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChartView>

QualitativeAnalysisDialog::QualitativeAnalysisDialog(QSharedPointer<Project> project, QWidget *parent)
    : QDialog(parent)
    , m_project(project)
{
    m_analysis.setProject(project);
    initUI();
}

QualitativeAnalysisDialog::~QualitativeAnalysisDialog()
{
}

void QualitativeAnalysisDialog::initUI()
{
    setWindowTitle(tr("FTA 定性分析"));
    setMinimumSize(800, 600);

    m_tabWidget = new QTabWidget(this);

    setupCutSetsTab();
    setupImportanceTab();
    setupPathSetsTab();
    setupWeakLinksTab();
    setupReportTab();

    m_exportButton = new QPushButton(tr("导出PDF"), this);
    connect(m_exportButton, &QPushButton::clicked, this, &QualitativeAnalysisDialog::onExportPDF);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_exportButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_tabWidget);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
}

void QualitativeAnalysisDialog::setupCutSetsTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);

    m_cutSetsTable = new QTableWidget(tab);
    m_cutSetsTable->setColumnCount(3);
    m_cutSetsTable->setHorizontalHeaderLabels({tr("序号"), tr("阶数"), tr("底事件")});
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QList<QList<QString>> cutSets = m_analysis.calculateMinimalCutSets();
    m_cutSetsTable->setRowCount(cutSets.size());

    int index = 1;
    for (const QList<QString> &cutSet : cutSets) {
        QTableWidgetItem *indexItem = new QTableWidgetItem(QString::number(index++));
        QTableWidgetItem *orderItem = new QTableWidgetItem(QString::number(cutSet.size()));

        QStringList eventNames;
        for (const QString &eventId : cutSet) {
            QSharedPointer<Event> event = m_project->event(eventId);
            if (event) {
                eventNames.append(event->name());
            } else {
                eventNames.append(eventId);
            }
        }
        QTableWidgetItem *eventsItem = new QTableWidgetItem(eventNames.join(", "));

        m_cutSetsTable->setItem(index - 2, 0, indexItem);
        m_cutSetsTable->setItem(index - 2, 1, orderItem);
        m_cutSetsTable->setItem(index - 2, 2, eventsItem);
    }

    layout->addWidget(m_cutSetsTable);
    m_tabWidget->addTab(tab, tr("最小割集"));
}

void QualitativeAnalysisDialog::setupImportanceTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);

    QHBoxLayout *hLayout = new QHBoxLayout();

    m_importanceTable = new QTableWidget(tab);
    m_importanceTable->setColumnCount(3);
    m_importanceTable->setHorizontalHeaderLabels({tr("排名"), tr("底事件"), tr("结构重要度")});
    m_importanceTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QList<QPair<QString, double>> importance = m_analysis.calculateStructuralImportance();
    m_importanceTable->setRowCount(importance.size());

    QStringList categories;
    QList<double> values;

    int index = 1;
    for (const QPair<QString, double> &pair : importance) {
        QTableWidgetItem *rankItem = new QTableWidgetItem(QString::number(index++));

        QSharedPointer<Event> event = m_project->event(pair.first);
        QString eventName = event ? event->name() : pair.first;
        QTableWidgetItem *nameItem = new QTableWidgetItem(eventName);

        QTableWidgetItem *scoreItem = new QTableWidgetItem(QString::number(pair.second, 'f', 4));

        m_importanceTable->setItem(index - 2, 0, rankItem);
        m_importanceTable->setItem(index - 2, 1, nameItem);
        m_importanceTable->setItem(index - 2, 2, scoreItem);

        categories.append(eventName.left(10) + (eventName.size() > 10 ? "..." : ""));
        values.append(pair.second);
    }

    hLayout->addWidget(m_importanceTable);

    QtCharts::QBarSet *set = new QtCharts::QBarSet(tr("结构重要度"));
    for (double value : values) {
        *set << value;
    }

    QtCharts::QBarSeries *series = new QtCharts::QBarSeries();
    series->append(set);

    QtCharts::QChart *chart = new QtCharts::QChart();
    chart->addSeries(series);
    chart->setTitle(tr("结构重要度分布"));
    chart->setAnimationOptions(QtCharts::QChart::SeriesAnimations);

    QtCharts::QBarCategoryAxis *axisX = new QtCharts::QBarCategoryAxis();
    axisX->append(categories);
    chart->createDefaultAxes();
    chart->setAxisX(axisX, series);

    QtCharts::QValueAxis *axisY = qobject_cast<QtCharts::QValueAxis*>(chart->axisY());
    if (axisY) {
        axisY->setRange(0, 1);
    }

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    m_importanceChartView = new QtCharts::QChartView(chart);
    m_importanceChartView->setRenderHint(QPainter::Antialiasing);
    m_importanceChartView->setMinimumWidth(400);

    hLayout->addWidget(m_importanceChartView);
    layout->addLayout(hLayout);

    m_tabWidget->addTab(tab, tr("结构重要度"));
}

void QualitativeAnalysisDialog::setupPathSetsTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);

    m_pathSetsTable = new QTableWidget(tab);
    m_pathSetsTable->setColumnCount(3);
    m_pathSetsTable->setHorizontalHeaderLabels({tr("序号"), tr("阶数"), tr("底事件")});
    m_pathSetsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QList<QList<QString>> pathSets = m_analysis.calculateMinimalPathSets();
    m_pathSetsTable->setRowCount(pathSets.size());

    int index = 1;
    for (const QList<QString> &pathSet : pathSets) {
        QTableWidgetItem *indexItem = new QTableWidgetItem(QString::number(index++));
        QTableWidgetItem *orderItem = new QTableWidgetItem(QString::number(pathSet.size()));

        QStringList eventNames;
        for (const QString &eventId : pathSet) {
            QSharedPointer<Event> event = m_project->event(eventId);
            if (event) {
                eventNames.append(event->name());
            } else {
                eventNames.append(eventId);
            }
        }
        QTableWidgetItem *eventsItem = new QTableWidgetItem(eventNames.join(", "));

        m_pathSetsTable->setItem(index - 2, 0, indexItem);
        m_pathSetsTable->setItem(index - 2, 1, orderItem);
        m_pathSetsTable->setItem(index - 2, 2, eventsItem);
    }

    layout->addWidget(m_pathSetsTable);
    m_tabWidget->addTab(tab, tr("最小径集"));
}

void QualitativeAnalysisDialog::setupWeakLinksTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);

    m_weakLinksTable = new QTableWidget(tab);
    m_weakLinksTable->setColumnCount(2);
    m_weakLinksTable->setHorizontalHeaderLabels({tr("序号"), tr("薄弱环节")});
    m_weakLinksTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QList<QString> weakLinks = m_analysis.identifyWeakLinks();
    m_weakLinksTable->setRowCount(weakLinks.size());

    int index = 1;
    for (const QString &eventId : weakLinks) {
        QTableWidgetItem *indexItem = new QTableWidgetItem(QString::number(index++));

        QSharedPointer<Event> event = m_project->event(eventId);
        QString eventName = event ? event->name() : eventId;
        QTableWidgetItem *nameItem = new QTableWidgetItem(eventName);

        m_weakLinksTable->setItem(index - 2, 0, indexItem);
        m_weakLinksTable->setItem(index - 2, 1, nameItem);
    }

    layout->addWidget(m_weakLinksTable);

    QLabel *tipLabel = new QLabel(tr("<b>提示：</b>薄弱环节是指结构重要度较高的底事件，建议重点关注和改进。"), tab);
    tipLabel->setStyleSheet("color: #d63031;");
    layout->addWidget(tipLabel);

    m_tabWidget->addTab(tab, tr("薄弱环节"));
}

void QualitativeAnalysisDialog::setupReportTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);

    m_reportTextEdit = new QTextEdit(tab);
    m_reportTextEdit->setReadOnly(true);
    m_reportTextEdit->setPlainText(m_analysis.generateReportText());

    layout->addWidget(m_reportTextEdit);
    m_tabWidget->addTab(tab, tr("分析报告"));
}

void QualitativeAnalysisDialog::onExportPDF()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("导出PDF报告"), QString(), tr("PDF Files (*.pdf)"));
    if (filePath.isEmpty()) {
        return;
    }

    if (!filePath.endsWith(".pdf", Qt::CaseInsensitive)) {
        filePath += ".pdf";
    }

    QPdfWriter writer(filePath);
    writer.setPageSize(QPagedPaintDevice::A4);
    writer.setResolution(300);

    QPainter painter(&writer);
    painter.setRenderHint(QPainter::Antialiasing);

    QFont titleFont("SimHei", 16, QFont::Bold);
    QFont headerFont("SimHei", 12, QFont::Bold);
    QFont normalFont("SimHei", 10);

    painter.setFont(titleFont);
    painter.drawText(100, 50, tr("FTA 定性分析报告"));

    painter.setFont(normalFont);
    int yPos = 100;

    QString reportText = m_analysis.generateReportText();
    QStringList lines = reportText.split("\n");

    for (const QString &line : lines) {
        if (yPos > writer.height() - 50) {
            writer.newPage();
            yPos = 50;
        }

        if (line.startsWith("===")) {
            painter.setFont(headerFont);
            painter.drawText(50, yPos, line);
            painter.setFont(normalFont);
        } else if (line.startsWith("---")) {
            painter.drawLine(50, yPos + 5, writer.width() - 50, yPos + 5);
        } else {
            painter.drawText(50, yPos, line);
        }

        yPos += 18;
    }

    QMessageBox::information(this, tr("导出成功"), tr("PDF报告已导出到:\n%1").arg(filePath));
}