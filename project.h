#ifndef PROJECT_H
#define PROJECT_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonArray>
#include <QMap>
#include <QSharedPointer>

#include "event.h"

class Project
{
public:
    Project();
    ~Project();

    QString id() const;
    void setId(const QString &id);

    QString name() const;
    void setName(const QString &name);

    QString description() const;
    void setDescription(const QString &description);

    QString filePath() const;
    void setFilePath(const QString &filePath);

    QDateTime createdAt() const;
    void setCreatedAt(const QDateTime &dateTime);

    QDateTime modifiedAt() const;
    void setModifiedAt(const QDateTime &dateTime);

    QString version() const;
    void setVersion(const QString &version);

    QString author() const;
    void setAuthor(const QString &author);

    QString company() const;
    void setCompany(const QString &company);

    QString equipmentName() const;
    void setEquipmentName(const QString &equipmentName);

    QString equipmentModel() const;
    void setEquipmentModel(const QString &equipmentModel);

    QString equipmentSerial() const;
    void setEquipmentSerial(const QString &equipmentSerial);

    QMap<QString, QSharedPointer<Event>> events() const;
    QSharedPointer<Event> event(const QString &eventId) const;
    void addEvent(QSharedPointer<Event> event);
    void removeEvent(const QString &eventId);
    bool hasEvent(const QString &eventId) const;

    QString topEventId() const;
    void setTopEventId(const QString &eventId);

    QJsonObject toJson() const;
    void fromJson(const QJsonObject &json);

    static QString generateId();

private:
    QString m_id;
    QString m_name;
    QString m_description;
    QString m_filePath;
    QDateTime m_createdAt;
    QDateTime m_modifiedAt;
    QString m_version;
    QString m_author;
    QString m_company;
    QString m_equipmentName;
    QString m_equipmentModel;
    QString m_equipmentSerial;
    QMap<QString, QSharedPointer<Event>> m_events;
    QString m_topEventId;
};

#endif // PROJECT_H
