#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H

#include <QObject>
#include <QSharedPointer>
#include <QString>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

#include "project.h"

class ProjectManager : public QObject
{
    Q_OBJECT

public:
    static ProjectManager& instance();
    
    bool hasCurrentProject() const;
    QSharedPointer<Project> currentProject() const;
    
    void newProject();
    void editProjectInfo();
    bool openProject(const QString &filePath);
    bool saveProject();
    bool saveProjectAs(const QString &filePath);
    bool closeProject();
    
    bool isModified() const;
    void setModified(bool modified);
    
    QString currentFilePath() const;
    QString currentProjectName() const;
    
    QString projectFileFilter() const;
    QString projectFileExtension() const;

signals:
    void projectCreated();
    void projectOpened();
    void projectSaved();
    void projectClosed();
    void projectInfoChanged();
    void projectModifiedChanged(bool modified);
    void projectError(const QString &errorMessage);

private:
    ProjectManager();
    ~ProjectManager();
    
    ProjectManager(const ProjectManager&) = delete;
    ProjectManager& operator=(const ProjectManager&) = delete;
    
    bool loadFromFile(const QString &filePath);
    bool saveToFile(const QString &filePath);
    bool askSaveIfNeeded();
    
    QSharedPointer<Project> m_currentProject;
    bool m_isModified;
};

#endif // PROJECTMANAGER_H
