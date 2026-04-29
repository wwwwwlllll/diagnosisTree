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

class Widget : public QMainWindow
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void onNewProject();
    void onOpenProject();
    void onSaveProject();
    void onSaveProjectAs();
    void onCloseProject();
    void onEditProjectInfo();
    void onExit();
    void onQualitativeAnalysis();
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

    QMenu *m_fileMenu;
    QMenu *m_analysisMenu;
    
    QAction *m_newProjectAction;
    QAction *m_openProjectAction;
    QAction *m_saveProjectAction;
    QAction *m_saveProjectAsAction;
    QAction *m_closeProjectAction;
    QAction *m_editProjectInfoAction;
    QAction *m_exitAction;
    QAction *m_qualitativeAnalysisAction;
    
    QLabel *m_projectNameLabel;
    QLabel *m_modifiedLabel;
    
    MainWorkspace *m_mainWorkspace;
};
#endif // WIDGET_H
