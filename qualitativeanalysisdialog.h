#ifndef QUALITATIVEANALYSISDIALOG_H
#define QUALITATIVEANALYSISDIALOG_H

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
#include <QChart>
#include <QChartView>
#include <QBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include <QValueAxis>
#include <QHorizontalBarSeries>
#include <QAbstractAxis>
#include <QSharedPointer>

#include "qualitativeanalysis.h"
#include "project.h"

QT_CHARTS_USE_NAMESPACE

/**
 * @brief 定性分析结果展示对话框
 * 
 * 该对话框用于展示FTA定性分析的结果，包括：
 * 1. 执行摘要
 * 2. 最小割集清单（表格形式）
 * 3. 结构重要度排序（表格+柱状图）
 * 4. 最小径集与薄弱环节
 * 5. 深度洞察与改进建议
 * 
 * 提供PDF导出功能，可以将分析结果导出为包含图表的PDF文档。
 */
class QualitativeAnalysisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit QualitativeAnalysisDialog(QWidget *parent = nullptr);
    ~QualitativeAnalysisDialog();

    /**
     * @brief 设置项目并执行分析
     * @param project 项目对象
     */
    void setProjectAndAnalyze(const QSharedPointer<Project> &project);
    
    /**
     * @brief 获取分析结果
     * @return 定性分析结果
     */
    QualitativeAnalysisResult analysisResult() const;

private slots:
    /**
     * @brief 导出为PDF
     */
    void onExportToPdf();
    
    /**
     * @brief 重新执行分析
     */
    void onReAnalyze();
    
    /**
     * @brief 关闭对话框
     */
    void onClose();

private:
    /**
     * @brief 创建UI界面
     */
    void createUi();
    
    /**
     * @brief 更新所有显示内容
     */
    void updateAllDisplays();
    
    /**
     * @brief 更新执行摘要
     */
    void updateExecutiveSummary();
    
    /**
     * @brief 更新最小割集表格
     */
    void updateMinimalCutSetsTable();
    
    /**
     * @brief 更新结构重要度表格
     */
    void updateImportanceTable();
    
    /**
     * @brief 更新结构重要度图表
     */
    void updateImportanceChart();
    
    /**
     * @brief 更新最小径集表格
     */
    void updateMinimalPathSetsTable();
    
    /**
     * @brief 更新薄弱环节显示
     */
    void updateWeakLinksDisplay();
    
    /**
     * @brief 更新深度洞察与建议
     */
    void updateInsightsAndSuggestions();
    
    /**
     * @brief 生成PDF文档
     * @param filePath 文件路径
     * @return 成功返回true
     */
    bool generatePdf(const QString &filePath);
    
    /**
     * @brief 清除所有显示内容
     */
    void clearAllDisplays();

    QSharedPointer<Project> m_project;          ///< 当前项目
    QualitativeAnalysisResult m_analysisResult;  ///< 分析结果
    QualitativeAnalysis m_analysisEngine;         ///< 分析引擎
    
    // UI组件
    QVBoxLayout *m_mainLayout;
    
    QTabWidget *m_tabWidget;
    
    QWidget *m_summaryTab;
    QTextEdit *m_summaryText;
    
    QWidget *m_cutSetsTab;
    QTableWidget *m_cutSetsTable;
    
    QWidget *m_importanceTab;
    QTableWidget *m_importanceTable;
    QChartView *m_importanceChartView;
    QWidget *m_importanceChartWidget;
    
    QWidget *m_pathSetsTab;
    QTableWidget *m_pathSetsTable;
    
    QWidget *m_weakLinksTab;
    QTextEdit *m_weakLinksText;
    QTableWidget *m_weakLinksTable;
    
    QWidget *m_insightsTab;
    QTextEdit *m_insightsText;
    
    // 按钮
    QPushButton *m_exportPdfButton;
    QPushButton *m_reAnalyzeButton;
    QPushButton *m_closeButton;
    
    // 统计信息标签
    QLabel *m_totalEventsLabel;
    QLabel *m_totalCutSetsLabel;
    QLabel *m_minOrderLabel;
    QLabel *m_maxOrderLabel;
};

#endif // QUALITATIVEANALYSISDIALOG_H
