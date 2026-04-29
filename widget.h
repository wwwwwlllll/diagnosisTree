#ifndef WIDGET_H
#define WIDGET_H

#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QStatusBar>
#include <QLabel>
#include <QMessageBox>
#include <QFileDialog>
#include <QVBoxLayout>

class MainWorkspace;
class QualitativeAnalysisDialog;
class QuantitativeAnalysisDialog;

/**
 * @brief 主窗口类
 * 
 * 继承自QMainWindow，是应用程序的主窗口。
 * 包含菜单栏、状态栏、主工作区等组件。
 */
class Widget : public QMainWindow
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    // 文件菜单槽函数
    void onNewProject();
    void onOpenProject();
    void onSaveProject();
    void onSaveProjectAs();
    void onCloseProject();
    void onEditProjectInfo();
    void onExit();
    
    // 分析菜单槽函数
    void onQualitativeAnalysis();
    void onQuantitativeAnalysis();
    
    // 项目管理器信号槽函数
    void onProjectCreated();
    void onProjectOpened();
    void onProjectSaved();
    void onProjectClosed();
    void onProjectInfoChanged();
    void onProjectModifiedChanged(bool modified);
    void onProjectError(const QString &errorMessage);
    void onWorkspaceModified();

private:
    void createActions();
    void createMenus();
    void createStatusBar();
    void createCentralWidget();
    void updateWindowTitle();
    void updateActions();

    // 菜单
    QMenu *m_fileMenu;
    QMenu *m_analysisMenu;    ///< 分析菜单
    
    // 文件菜单动作
    QAction *m_newProjectAction;
    QAction *m_openProjectAction;
    QAction *m_saveProjectAction;
    QAction *m_saveProjectAsAction;
    QAction *m_closeProjectAction;
    QAction *m_editProjectInfoAction;
    QAction *m_exitAction;
    
    // 分析菜单动作
    QAction *m_qualitativeAnalysisAction;  ///< 定性分析动作
    QAction *m_quantitativeAnalysisAction; ///< 定量分析动作
    
    // 状态栏标签
    QLabel *m_projectNameLabel;
    QLabel *m_modifiedLabel;
    
    // UI组件
    MainWorkspace *m_mainWorkspace;
};
#endif // WIDGET_H
