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
    void onExit();
    void onProjectCreated();
    void onProjectOpened();
    void onProjectSaved();
    void onProjectClosed();
    void onProjectModifiedChanged(bool modified);
    void onProjectError(const QString &errorMessage);

private:
    void createActions();
    void createMenus();
    void createStatusBar();
    void updateWindowTitle();
    void updateActions();

    QMenu *m_fileMenu;
    
    QAction *m_newProjectAction;
    QAction *m_openProjectAction;
    QAction *m_saveProjectAction;
    QAction *m_saveProjectAsAction;
    QAction *m_closeProjectAction;
    QAction *m_exitAction;
    
    QLabel *m_projectNameLabel;
    QLabel *m_modifiedLabel;
};
#endif // WIDGET_H
