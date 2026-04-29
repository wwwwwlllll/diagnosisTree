#include "widget.h"
#include "projectmanager.h"
#include "mainworkspace.h"
#include "qualitativeanalysisdialog.h"
#include "quantitativeanalysisdialog.h"

Widget::Widget(QWidget *parent)
    : QMainWindow(parent)
    , m_fileMenu(nullptr)
    , m_analysisMenu(nullptr)
    , m_newProjectAction(nullptr)
    , m_openProjectAction(nullptr)
    , m_saveProjectAction(nullptr)
    , m_saveProjectAsAction(nullptr)
    , m_closeProjectAction(nullptr)
    , m_editProjectInfoAction(nullptr)
    , m_exitAction(nullptr)
    , m_qualitativeAnalysisAction(nullptr)
    , m_quantitativeAnalysisAction(nullptr)
    , m_projectNameLabel(nullptr)
    , m_modifiedLabel(nullptr)
    , m_mainWorkspace(nullptr)
{
    setMinimumSize(1024, 768);
    
    createActions();
    createMenus();
    createStatusBar();
    createCentralWidget();
    updateWindowTitle();
    updateActions();
    
    ProjectManager &pm = ProjectManager::instance();
    
    connect(&pm, &ProjectManager::projectCreated,
            this, &Widget::onProjectCreated);
    connect(&pm, &ProjectManager::projectOpened,
            this, &Widget::onProjectOpened);
    connect(&pm, &ProjectManager::projectSaved,
            this, &Widget::onProjectSaved);
    connect(&pm, &ProjectManager::projectClosed,
            this, &Widget::onProjectClosed);
    connect(&pm, &ProjectManager::projectInfoChanged,
            this, &Widget::onProjectInfoChanged);
    connect(&pm, &ProjectManager::projectModifiedChanged,
            this, &Widget::onProjectModifiedChanged);
    connect(&pm, &ProjectManager::projectError,
            this, &Widget::onProjectError);
}

Widget::~Widget()
{
}

void Widget::onNewProject()
{
    ProjectManager::instance().newProject();
}

void Widget::onOpenProject()
{
    ProjectManager &pm = ProjectManager::instance();
    
    QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("Open FTA Project"),
        QString(),
        pm.projectFileFilter()
    );
    
    if (!filePath.isEmpty()) {
        pm.openProject(filePath);
    }
}

void Widget::onSaveProject()
{
    ProjectManager &pm = ProjectManager::instance();
    
    if (pm.currentFilePath().isEmpty()) {
        onSaveProjectAs();
    } else {
        pm.saveProject();
    }
}

void Widget::onSaveProjectAs()
{
    ProjectManager &pm = ProjectManager::instance();
    
    QString filePath = QFileDialog::getSaveFileName(
        this,
        tr("Save FTA Project As"),
        QString(),
        pm.projectFileFilter()
    );
    
    if (!filePath.isEmpty()) {
        if (!filePath.endsWith("." + pm.projectFileExtension(), Qt::CaseInsensitive)) {
            filePath += "." + pm.projectFileExtension();
        }
        pm.saveProjectAs(filePath);
    }
}

void Widget::onCloseProject()
{
    ProjectManager::instance().closeProject();
}

void Widget::onEditProjectInfo()
{
    ProjectManager::instance().editProjectInfo();
}

void Widget::onExit()
{
    close();
}

void Widget::onProjectCreated()
{
    updateWindowTitle();
    updateActions();
    
    ProjectManager &pm = ProjectManager::instance();
    if (m_projectNameLabel) {
        m_projectNameLabel->setText(tr("Project: %1").arg(pm.currentProjectName()));
    }
    
    // 设置项目到主工作区
    if (m_mainWorkspace && pm.currentProject()) {
        m_mainWorkspace->setProject(pm.currentProject());
    }
    
    statusBar()->showMessage(tr("New project created"), 3000);
}

void Widget::onProjectOpened()
{
    updateWindowTitle();
    updateActions();
    
    ProjectManager &pm = ProjectManager::instance();
    if (m_projectNameLabel) {
        m_projectNameLabel->setText(tr("Project: %1").arg(pm.currentProjectName()));
    }
    
    // 设置项目到主工作区
    if (m_mainWorkspace && pm.currentProject()) {
        m_mainWorkspace->setProject(pm.currentProject());
    }
    
    statusBar()->showMessage(tr("Project opened: %1").arg(pm.currentFilePath()), 3000);
}

void Widget::onProjectSaved()
{
    updateWindowTitle();
    updateActions();
    
    ProjectManager &pm = ProjectManager::instance();
    statusBar()->showMessage(tr("Project saved: %1").arg(pm.currentFilePath()), 3000);
}

void Widget::onProjectClosed()
{
    updateWindowTitle();
    updateActions();
    
    // 清除主工作区的项目
    if (m_mainWorkspace) {
        m_mainWorkspace->clearProject();
    }
    
    if (m_projectNameLabel) {
        m_projectNameLabel->setText(tr("No project"));
    }
    if (m_modifiedLabel) {
        m_modifiedLabel->setText(QString());
    }
    
    statusBar()->showMessage(tr("Project closed"), 3000);
}

void Widget::onProjectInfoChanged()
{
    updateWindowTitle();
    
    ProjectManager &pm = ProjectManager::instance();
    if (m_projectNameLabel && pm.hasCurrentProject()) {
        m_projectNameLabel->setText(tr("Project: %1").arg(pm.currentProjectName()));
    }
    
    statusBar()->showMessage(tr("Project information updated"), 3000);
}

void Widget::onProjectModifiedChanged(bool modified)
{
    updateWindowTitle();
    
    if (m_modifiedLabel) {
        m_modifiedLabel->setText(modified ? tr("Modified") : QString());
    }
}

void Widget::onProjectError(const QString &errorMessage)
{
    QMessageBox::critical(this, tr("Project Error"), errorMessage);
    statusBar()->showMessage(tr("Error: %1").arg(errorMessage), 5000);
}

void Widget::onQualitativeAnalysis()
{
    ProjectManager &pm = ProjectManager::instance();
    
    if (!pm.hasCurrentProject()) {
        QMessageBox::information(this, tr("Information"), 
            tr("Please open a project first before performing analysis."));
        return;
    }
    
    QualitativeAnalysisDialog dialog(this);
    dialog.setProjectAndAnalyze(pm.currentProject());
    dialog.exec();
}

void Widget::onQuantitativeAnalysis()
{
    ProjectManager &pm = ProjectManager::instance();
    
    if (!pm.hasCurrentProject()) {
        QMessageBox::information(this, tr("Information"), 
            tr("Please open a project first before performing analysis."));
        return;
    }
    
    QuantitativeAnalysisDialog dialog(this);
    dialog.setProject(pm.currentProject());
    dialog.exec();
}

void Widget::createActions()
{
    m_newProjectAction = new QAction(tr("&New Project"), this);
    m_newProjectAction->setShortcut(QKeySequence::New);
    m_newProjectAction->setStatusTip(tr("Create a new FTA project"));
    connect(m_newProjectAction, &QAction::triggered, this, &Widget::onNewProject);
    
    m_openProjectAction = new QAction(tr("&Open Project..."), this);
    m_openProjectAction->setShortcut(QKeySequence::Open);
    m_openProjectAction->setStatusTip(tr("Open an existing FTA project"));
    connect(m_openProjectAction, &QAction::triggered, this, &Widget::onOpenProject);
    
    m_saveProjectAction = new QAction(tr("&Save Project"), this);
    m_saveProjectAction->setShortcut(QKeySequence::Save);
    m_saveProjectAction->setStatusTip(tr("Save the current FTA project"));
    connect(m_saveProjectAction, &QAction::triggered, this, &Widget::onSaveProject);
    
    m_saveProjectAsAction = new QAction(tr("Save Project &As..."), this);
    m_saveProjectAsAction->setShortcut(QKeySequence::SaveAs);
    m_saveProjectAsAction->setStatusTip(tr("Save the current FTA project with a new name"));
    connect(m_saveProjectAsAction, &QAction::triggered, this, &Widget::onSaveProjectAs);
    
    m_closeProjectAction = new QAction(tr("&Close Project"), this);
    m_closeProjectAction->setStatusTip(tr("Close the current FTA project"));
    connect(m_closeProjectAction, &QAction::triggered, this, &Widget::onCloseProject);
    
    m_editProjectInfoAction = new QAction(tr("&Project Information..."), this);
    m_editProjectInfoAction->setStatusTip(tr("Edit current project information"));
    connect(m_editProjectInfoAction, &QAction::triggered, this, &Widget::onEditProjectInfo);
    
    m_exitAction = new QAction(tr("E&xit"), this);
    m_exitAction->setShortcut(QKeySequence::Quit);
    m_exitAction->setStatusTip(tr("Exit the application"));
    connect(m_exitAction, &QAction::triggered, this, &Widget::onExit);
    
    // 分析菜单动作
    m_qualitativeAnalysisAction = new QAction(tr("&Qualitative Analysis..."), this);
    m_qualitativeAnalysisAction->setShortcut(QKeySequence("F6"));
    m_qualitativeAnalysisAction->setStatusTip(
        tr("Perform qualitative analysis: minimal cut sets, structural importance, etc."));
    connect(m_qualitativeAnalysisAction, &QAction::triggered, 
            this, &Widget::onQualitativeAnalysis);
    
    m_quantitativeAnalysisAction = new QAction(tr("&Quantitative Analysis..."), this);
    m_quantitativeAnalysisAction->setShortcut(QKeySequence("F7"));
    m_quantitativeAnalysisAction->setStatusTip(
        tr("Perform quantitative analysis: probability calculation, importance analysis, etc."));
    connect(m_quantitativeAnalysisAction, &QAction::triggered, 
            this, &Widget::onQuantitativeAnalysis);
}

void Widget::createMenus()
{
    m_fileMenu = menuBar()->addMenu(tr("&File"));
    m_fileMenu->addAction(m_newProjectAction);
    m_fileMenu->addAction(m_openProjectAction);
    m_fileMenu->addSeparator();
    m_fileMenu->addAction(m_saveProjectAction);
    m_fileMenu->addAction(m_saveProjectAsAction);
    m_fileMenu->addSeparator();
    m_fileMenu->addAction(m_closeProjectAction);
    m_fileMenu->addAction(m_editProjectInfoAction);
    m_fileMenu->addSeparator();
    m_fileMenu->addAction(m_exitAction);
    
    // 分析菜单
    m_analysisMenu = menuBar()->addMenu(tr("&Analysis"));
    m_analysisMenu->addAction(m_qualitativeAnalysisAction);
    m_analysisMenu->addAction(m_quantitativeAnalysisAction);
}

void Widget::createStatusBar()
{
    statusBar()->setSizeGripEnabled(true);
    
    m_projectNameLabel = new QLabel(tr("No project"));
    m_projectNameLabel->setIndent(10);
    statusBar()->addPermanentWidget(m_projectNameLabel, 1);
    
    m_modifiedLabel = new QLabel();
    m_modifiedLabel->setIndent(10);
    statusBar()->addPermanentWidget(m_modifiedLabel, 0);
}

void Widget::updateWindowTitle()
{
    ProjectManager &pm = ProjectManager::instance();
    
    if (pm.hasCurrentProject()) {
        QString title = pm.currentProjectName();
        if (pm.isModified()) {
            title += " *";
        }
        title += " - " + tr("FTA Diagnosis Tree");
        setWindowTitle(title);
    } else {
        setWindowTitle(tr("FTA Diagnosis Tree"));
    }
}

void Widget::updateActions()
{
    ProjectManager &pm = ProjectManager::instance();
    bool hasProject = pm.hasCurrentProject();
    
    m_saveProjectAction->setEnabled(hasProject);
    m_saveProjectAsAction->setEnabled(hasProject);
    m_closeProjectAction->setEnabled(hasProject);
    m_editProjectInfoAction->setEnabled(hasProject);
    m_qualitativeAnalysisAction->setEnabled(hasProject);
}

void Widget::createCentralWidget()
{
    // 创建主工作区
    m_mainWorkspace = new MainWorkspace(this);
    
    // 连接主工作区的修改信号
    connect(m_mainWorkspace, &MainWorkspace::workspaceModified,
            this, &Widget::onWorkspaceModified);
    
    // 设置为中央部件
    setCentralWidget(m_mainWorkspace);
}

void Widget::onWorkspaceModified()
{
    // 标记项目为已修改
    ProjectManager::instance().setModified(true);
}

