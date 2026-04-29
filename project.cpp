#include "project.h"
#include <QUuid>
#include <QJsonValue>

Project::Project()
    : m_id(generateId())
    , m_name("Unnamed Project")
    , m_description("")
    , m_filePath("")
    , m_createdAt(QDateTime::currentDateTime())
    , m_modifiedAt(QDateTime::currentDateTime())
    , m_version("1.0")
    , m_author("")
    , m_company("")
    , m_equipmentName("")
    , m_equipmentModel("")
    , m_equipmentSerial("")
    , m_topEventId("")
{
}

Project::~Project()
{
}

QString Project::id() const
{
    return m_id;
}

void Project::setId(const QString &id)
{
    m_id = id;
}

QString Project::name() const
{
    return m_name;
}

void Project::setName(const QString &name)
{
    m_name = name;
}

QString Project::description() const
{
    return m_description;
}

void Project::setDescription(const QString &description)
{
    m_description = description;
}

QString Project::filePath() const
{
    return m_filePath;
}

void Project::setFilePath(const QString &filePath)
{
    m_filePath = filePath;
}

QDateTime Project::createdAt() const
{
    return m_createdAt;
}

void Project::setCreatedAt(const QDateTime &dateTime)
{
    m_createdAt = dateTime;
}

QDateTime Project::modifiedAt() const
{
    return m_modifiedAt;
}

void Project::setModifiedAt(const QDateTime &dateTime)
{
    m_modifiedAt = dateTime;
}

QString Project::version() const
{
    return m_version;
}

void Project::setVersion(const QString &version)
{
    m_version = version;
}

QString Project::author() const
{
    return m_author;
}

void Project::setAuthor(const QString &author)
{
    m_author = author;
}

QString Project::company() const
{
    return m_company;
}

void Project::setCompany(const QString &company)
{
    m_company = company;
}

QString Project::equipmentName() const
{
    return m_equipmentName;
}

void Project::setEquipmentName(const QString &equipmentName)
{
    m_equipmentName = equipmentName;
}

QString Project::equipmentModel() const
{
    return m_equipmentModel;
}

void Project::setEquipmentModel(const QString &equipmentModel)
{
    m_equipmentModel = equipmentModel;
}

QString Project::equipmentSerial() const
{
    return m_equipmentSerial;
}

void Project::setEquipmentSerial(const QString &equipmentSerial)
{
    m_equipmentSerial = equipmentSerial;
}

QMap<QString, QSharedPointer<Event>> Project::events() const
{
    return m_events;
}

QSharedPointer<Event> Project::event(const QString &eventId) const
{
    if (m_events.contains(eventId)) {
        return m_events[eventId];
    }
    return QSharedPointer<Event>();
}

void Project::addEvent(QSharedPointer<Event> event)
{
    if (event && !event->id().isEmpty()) {
        m_events[event->id()] = event;
    }
}

void Project::removeEvent(const QString &eventId)
{
    m_events.remove(eventId);
}

bool Project::hasEvent(const QString &eventId) const
{
    return m_events.contains(eventId);
}

QString Project::topEventId() const
{
    return m_topEventId;
}

void Project::setTopEventId(const QString &eventId)
{
    m_topEventId = eventId;
}

QJsonObject Project::toJson() const
{
    QJsonObject json;
    
    QJsonObject projectInfo;
    projectInfo["id"] = m_id;
    projectInfo["name"] = m_name;
    projectInfo["description"] = m_description;
    projectInfo["createdAt"] = m_createdAt.toString(Qt::ISODate);
    projectInfo["modifiedAt"] = m_modifiedAt.toString(Qt::ISODate);
    projectInfo["version"] = m_version;
    projectInfo["author"] = m_author;
    projectInfo["company"] = m_company;
    
    QJsonObject equipmentInfo;
    equipmentInfo["name"] = m_equipmentName;
    equipmentInfo["model"] = m_equipmentModel;
    equipmentInfo["serial"] = m_equipmentSerial;
    
    QJsonArray eventsArray;
    QMapIterator<QString, QSharedPointer<Event>> it(m_events);
    while (it.hasNext()) {
        it.next();
        eventsArray.append(it.value()->toJson());
    }
    
    json["projectInfo"] = projectInfo;
    json["equipmentInfo"] = equipmentInfo;
    json["topEventId"] = m_topEventId;
    json["events"] = eventsArray;
    json["fileFormatVersion"] = "1.0";
    
    return json;
}

void Project::fromJson(const QJsonObject &json)
{
    if (json.contains("projectInfo") && json["projectInfo"].isObject()) {
        QJsonObject projectInfo = json["projectInfo"].toObject();
        
        if (projectInfo.contains("id") && projectInfo["id"].isString()) {
            m_id = projectInfo["id"].toString();
        }
        
        if (projectInfo.contains("name") && projectInfo["name"].isString()) {
            m_name = projectInfo["name"].toString();
        }
        
        if (projectInfo.contains("description") && projectInfo["description"].isString()) {
            m_description = projectInfo["description"].toString();
        }
        
        if (projectInfo.contains("createdAt") && projectInfo["createdAt"].isString()) {
            m_createdAt = QDateTime::fromString(projectInfo["createdAt"].toString(), Qt::ISODate);
        }
        
        if (projectInfo.contains("modifiedAt") && projectInfo["modifiedAt"].isString()) {
            m_modifiedAt = QDateTime::fromString(projectInfo["modifiedAt"].toString(), Qt::ISODate);
        }
        
        if (projectInfo.contains("version") && projectInfo["version"].isString()) {
            m_version = projectInfo["version"].toString();
        }
        
        if (projectInfo.contains("author") && projectInfo["author"].isString()) {
            m_author = projectInfo["author"].toString();
        }
        
        if (projectInfo.contains("company") && projectInfo["company"].isString()) {
            m_company = projectInfo["company"].toString();
        }
    }
    
    if (json.contains("equipmentInfo") && json["equipmentInfo"].isObject()) {
        QJsonObject equipmentInfo = json["equipmentInfo"].toObject();
        
        if (equipmentInfo.contains("name") && equipmentInfo["name"].isString()) {
            m_equipmentName = equipmentInfo["name"].toString();
        }
        
        if (equipmentInfo.contains("model") && equipmentInfo["model"].isString()) {
            m_equipmentModel = equipmentInfo["model"].toString();
        }
        
        if (equipmentInfo.contains("serial") && equipmentInfo["serial"].isString()) {
            m_equipmentSerial = equipmentInfo["serial"].toString();
        }
    }
    
    if (json.contains("topEventId") && json["topEventId"].isString()) {
        m_topEventId = json["topEventId"].toString();
    }
    
    if (json.contains("events") && json["events"].isArray()) {
        QJsonArray eventsArray = json["events"].toArray();
        m_events.clear();
        
        for (const QJsonValue &value : eventsArray) {
            if (value.isObject()) {
                QSharedPointer<Event> event = QSharedPointer<Event>(new Event());
                event->fromJson(value.toObject());
                m_events[event->id()] = event;
            }
        }
    }
}

QString Project::generateId()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}
