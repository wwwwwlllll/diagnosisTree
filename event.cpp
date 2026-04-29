#include "event.h"
#include <QJsonValue>

Event::Event()
    : m_type(EventType::BasicEvent)
    , m_gateType(GateType::OR)
    , m_probability(0.0)
    , m_probabilityUnit("")
    , m_positionX(0.0)
    , m_positionY(0.0)
{
}

Event::Event(const QString &id, const QString &name, EventType type)
    : m_id(id)
    , m_name(name)
    , m_description("")
    , m_type(type)
    , m_gateType(GateType::OR)
    , m_probability(0.0)
    , m_probabilityUnit("")
    , m_positionX(0.0)
    , m_positionY(0.0)
{
}

Event::~Event()
{
}

QString Event::id() const
{
    return m_id;
}

void Event::setId(const QString &id)
{
    m_id = id;
}

QString Event::name() const
{
    return m_name;
}

void Event::setName(const QString &name)
{
    m_name = name;
}

QString Event::description() const
{
    return m_description;
}

void Event::setDescription(const QString &description)
{
    m_description = description;
}

EventType Event::type() const
{
    return m_type;
}

void Event::setType(EventType type)
{
    m_type = type;
}

GateType Event::gateType() const
{
    return m_gateType;
}

void Event::setGateType(GateType type)
{
    m_gateType = type;
}

double Event::probability() const
{
    return m_probability;
}

void Event::setProbability(double probability)
{
    m_probability = probability;
}

QString Event::probabilityUnit() const
{
    return m_probabilityUnit;
}

void Event::setProbabilityUnit(const QString &unit)
{
    m_probabilityUnit = unit;
}

QList<QString> Event::childEventIds() const
{
    return m_childEventIds;
}

void Event::setChildEventIds(const QList<QString> &childIds)
{
    m_childEventIds = childIds;
}

void Event::addChildEventId(const QString &childId)
{
    if (!m_childEventIds.contains(childId)) {
        m_childEventIds.append(childId);
    }
}

void Event::removeChildEventId(const QString &childId)
{
    m_childEventIds.removeOne(childId);
}

double Event::positionX() const
{
    return m_positionX;
}

void Event::setPositionX(double x)
{
    m_positionX = x;
}

double Event::positionY() const
{
    return m_positionY;
}

void Event::setPositionY(double y)
{
    m_positionY = y;
}

QJsonObject Event::toJson() const
{
    QJsonObject json;
    json["id"] = m_id;
    json["name"] = m_name;
    json["description"] = m_description;
    json["type"] = eventTypeToString(m_type);
    json["gateType"] = gateTypeToString(m_gateType);
    json["probability"] = m_probability;
    json["probabilityUnit"] = m_probabilityUnit;
    
    QJsonArray childIdsArray;
    for (const QString &childId : m_childEventIds) {
        childIdsArray.append(childId);
    }
    json["childEventIds"] = childIdsArray;
    
    json["positionX"] = m_positionX;
    json["positionY"] = m_positionY;
    
    return json;
}

void Event::fromJson(const QJsonObject &json)
{
    if (json.contains("id") && json["id"].isString()) {
        m_id = json["id"].toString();
    }
    
    if (json.contains("name") && json["name"].isString()) {
        m_name = json["name"].toString();
    }
    
    if (json.contains("description") && json["description"].isString()) {
        m_description = json["description"].toString();
    }
    
    if (json.contains("type") && json["type"].isString()) {
        m_type = stringToEventType(json["type"].toString());
    }
    
    if (json.contains("gateType") && json["gateType"].isString()) {
        m_gateType = stringToGateType(json["gateType"].toString());
    }
    
    if (json.contains("probability") && json["probability"].isDouble()) {
        m_probability = json["probability"].toDouble();
    }
    
    if (json.contains("probabilityUnit") && json["probabilityUnit"].isString()) {
        m_probabilityUnit = json["probabilityUnit"].toString();
    }
    
    if (json.contains("childEventIds") && json["childEventIds"].isArray()) {
        QJsonArray childIdsArray = json["childEventIds"].toArray();
        m_childEventIds.clear();
        for (const QJsonValue &value : childIdsArray) {
            if (value.isString()) {
                m_childEventIds.append(value.toString());
            }
        }
    }
    
    if (json.contains("positionX") && json["positionX"].isDouble()) {
        m_positionX = json["positionX"].toDouble();
    }
    
    if (json.contains("positionY") && json["positionY"].isDouble()) {
        m_positionY = json["positionY"].toDouble();
    }
}

QString Event::eventTypeToString(EventType type)
{
    switch (type) {
        case EventType::TopEvent: return "TopEvent";
        case EventType::IntermediateEvent: return "IntermediateEvent";
        case EventType::BasicEvent: return "BasicEvent";
        case EventType::UndevelopedEvent: return "UndevelopedEvent";
        case EventType::ConditioningEvent: return "ConditioningEvent";
        case EventType::InEvent: return "InEvent";
        case EventType::OutEvent: return "OutEvent";
        default: return "BasicEvent";
    }
}

EventType Event::stringToEventType(const QString &str)
{
    if (str == "TopEvent") return EventType::TopEvent;
    else if (str == "IntermediateEvent") return EventType::IntermediateEvent;
    else if (str == "BasicEvent") return EventType::BasicEvent;
    else if (str == "UndevelopedEvent") return EventType::UndevelopedEvent;
    else if (str == "ConditioningEvent") return EventType::ConditioningEvent;
    else if (str == "InEvent") return EventType::InEvent;
    else if (str == "OutEvent") return EventType::OutEvent;
    else return EventType::BasicEvent;
}

QString Event::gateTypeToString(GateType type)
{
    switch (type) {
        case GateType::AND: return "AND";
        case GateType::OR: return "OR";
        case GateType::NOT: return "NOT";
        case GateType::XOR: return "XOR";
        case GateType::NAND: return "NAND";
        case GateType::NOR: return "NOR";
        case GateType::PriorityAND: return "PriorityAND";
        case GateType::Inhibit: return "Inhibit";
        case GateType::SequenceEnforcing: return "SequenceEnforcing";
        default: return "OR";
    }
}

GateType Event::stringToGateType(const QString &str)
{
    if (str == "AND") return GateType::AND;
    else if (str == "OR") return GateType::OR;
    else if (str == "NOT") return GateType::NOT;
    else if (str == "XOR") return GateType::XOR;
    else if (str == "NAND") return GateType::NAND;
    else if (str == "NOR") return GateType::NOR;
    else if (str == "PriorityAND") return GateType::PriorityAND;
    else if (str == "Inhibit") return GateType::Inhibit;
    else if (str == "SequenceEnforcing") return GateType::SequenceEnforcing;
    else return GateType::OR;
}
