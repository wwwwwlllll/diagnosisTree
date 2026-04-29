#ifndef QUALITATIVEANALYSISDIALOG_H
#define QUALITATIVEANALYSISDIALOG_H

#include <QDialog>
#include <QTabWidget>
#include <QTableWidget>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QSharedPointer>

#include "project.h"
#include "qualitativeanalysis.h"

class QualitativeAnalysisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit QualitativeAnalysisDialog(QSharedPointer<Project> project, QWidget *parent = nullptr);
    ~QualitativeAnalysisDialog();

private slots:
    void onExportPDF();

private:
    void initUI();
    void setupCutSetsTab();
    void setupImportanceTab();
    void setupPathSetsTab();
    void setupWeakLinksTab();
    void setupReportTab();

    QSharedPointer<Project> m_project;
    QualitativeAnalysis m_analysis;

    QTabWidget *m_tabWidget;
    QTableWidget *m_cutSetsTable;
    QTableWidget *m_importanceTable;
    QTableWidget *m_pathSetsTable;
    QTableWidget *m_weakLinksTable;
    QTextEdit *m_reportTextEdit;
    QtCharts::QChartView *m_importanceChartView;
    QPushButton *m_exportButton;
};

#endif // QUALITATIVEANALYSISDIALOG_H