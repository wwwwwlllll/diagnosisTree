#include "projectmanager.h"
#include "projectinfodialog.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QDateTime>
#include <QMessageBox>
#include <QApplication>

ProjectManager::ProjectManager()
    : QObject(nullptr)
    , m_currentProject(nullptr)
    , m_isModified(false)
{
}

ProjectManager::~ProjectManager()
{
    if (m_currentProject) {
        closeProject();
    }
}

ProjectManager& ProjectManager::instance()
{
    static ProjectManager instance;
    return instance;
}

bool ProjectManager::hasCurrentProject() const
{
    return !m_currentProject.isNull();
}

QSharedPointer<Project> ProjectManager::currentProject() const
{
    return m_currentProject;
}

void ProjectManager::newProject()
{
    if (m_currentProject) {
        if (!askSaveIfNeeded()) {
            return;
        }
    }
    
    // 创建新项目信息对话框
    ProjectInfoDialog dialog(nullptr, true);
    
    // 显示对话框，如果用户取消则不创建项目
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    
    // 创建新项目并设置信息
    m_currentProject = QSharedPointer<Project>(new Project());
    dialog.saveToProject(m_currentProject);
    
    m_isModified = false;
    
    emit projectCreated();
    emit projectModifiedChanged(false);
}

void ProjectManager::editProjectInfo()
{
    if (!m_currentProject) {
        return;
    }
    
    // 创建项目信息编辑对话框
    ProjectInfoDialog dialog(nullptr, false);
    
    // 从当前项目加载信息
    dialog.loadFromProject(m_currentProject);
    
    // 显示对话框
    if (dialog.exec() == QDialog::Accepted) {
        // 保存修改到项目
        dialog.saveToProject(m_currentProject);
        
        // 标记项目已修改
        setModified(true);
        
        emit projectInfoChanged();
    }
}

bool ProjectManager::openProject(const QString &filePath)
{
    if (m_currentProject) {
        if (!askSaveIfNeeded()) {
            return false;
        }
    }
    
    if (loadFromFile(filePath)) {
        m_currentProject->setFilePath(filePath);
        m_isModified = false;
        emit projectOpened();
        emit projectModifiedChanged(false);
        return true;
    }
    
    return false;
}

bool ProjectManager::saveProject()
{
    if (!m_currentProject) {
        return false;
    }
    
    if (m_currentProject->filePath().isEmpty()) {
        emit projectError(tr("Project has no file path. Use 'Save As' instead."));
        return false;
    }
    
    if (saveToFile(m_currentProject->filePath())) {
        m_isModified = false;
        emit projectSaved();
        emit projectModifiedChanged(false);
        return true;
    }
    
    return false;
}

bool ProjectManager::saveProjectAs(const QString &filePath)
{
    if (!m_currentProject) {
        return false;
    }
    
    if (saveToFile(filePath)) {
        m_currentProject->setFilePath(filePath);
        m_isModified = false;
        emit projectSaved();
        emit projectModifiedChanged(false);
        return true;
    }
    
    return false;
}

bool ProjectManager::closeProject()
{
    if (!m_currentProject) {
        return true;
    }
    
    if (!askSaveIfNeeded()) {
        return false;
    }
    
    m_currentProject.clear();
    m_isModified = false;
    emit projectClosed();
    emit projectModifiedChanged(false);
    return true;
}

bool ProjectManager::isModified() const
{
    return m_isModified;
}

void ProjectManager::setModified(bool modified)
{
    if (m_isModified != modified) {
        m_isModified = modified;
        emit projectModifiedChanged(modified);
    }
}

QString ProjectManager::currentFilePath() const
{
    if (m_currentProject) {
        return m_currentProject->filePath();
    }
    return QString();
}

QString ProjectManager::currentProjectName() const
{
    if (m_currentProject) {
        return m_currentProject->name();
    }
    return QString();
}

QString ProjectManager::projectFileFilter() const
{
    return tr("FTA Project Files (*.ftaproj);;All Files (*)");
}

QString ProjectManager::projectFileExtension() const
{
    return "ftaproj";
}

bool ProjectManager::loadFromFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        emit projectError(tr("Cannot open file: %1").arg(file.errorString()));
        return false;
    }
    
    QByteArray fileData = file.readAll();
    file.close();
    
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(fileData, &parseError);
    
    if (parseError.error != QJsonParseError::NoError) {
        emit projectError(tr("JSON parse error: %1 at position %2")
                          .arg(parseError.errorString())
                          .arg(parseError.offset));
        return false;
    }
    
    if (!doc.isObject()) {
        emit projectError(tr("Invalid project file format"));
        return false;
    }
    
    QJsonObject rootObj = doc.object();
    
    if (!rootObj.contains("fileFormatVersion")) {
        emit projectError(tr("Missing file format version"));
        return false;
    }
    
    m_currentProject = QSharedPointer<Project>(new Project());
    m_currentProject->fromJson(rootObj);
    m_currentProject->setFilePath(filePath);
    
    return true;
}

bool ProjectManager::saveToFile(const QString &filePath)
{
    if (!m_currentProject) {
        return false;
    }
    
    m_currentProject->setModifiedAt(QDateTime::currentDateTime());
    
    QJsonObject rootObj = m_currentProject->toJson();
    QJsonDocument doc(rootObj);
    QByteArray jsonData = doc.toJson(QJsonDocument::Indented);
    
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit projectError(tr("Cannot open file for writing: %1").arg(file.errorString()));
        return false;
    }
    
    qint64 bytesWritten = file.write(jsonData);
    file.close();
    
    if (bytesWritten != jsonData.size()) {
        emit projectError(tr("Failed to write complete data to file"));
        return false;
    }
    
    return true;
}

bool ProjectManager::askSaveIfNeeded()
{
    if (!m_currentProject || !m_isModified) {
        return true;
    }
    
    QString projectName = m_currentProject->name();
    if (projectName.isEmpty()) {
        projectName = tr("Untitled Project");
    }
    
    QMessageBox msgBox;
    msgBox.setWindowTitle(tr("Save Changes"));
    msgBox.setText(tr("The project '%1' has been modified.").arg(projectName));
    msgBox.setInformativeText(tr("Do you want to save your changes?"));
    msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Save);
    msgBox.setIcon(QMessageBox::Question);
    
    int result = msgBox.exec();
    
    switch (result) {
        case QMessageBox::Save:
            if (m_currentProject->filePath().isEmpty()) {
                return false;
            }
            return saveProject();
            
        case QMessageBox::Discard:
            return true;
            
        case QMessageBox::Cancel:
        default:
            return false;
    }
}
