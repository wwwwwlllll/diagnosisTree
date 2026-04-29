#ifndef EVENT_H
#define EVENT_H

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QList>

enum class EventType {
    TopEvent,
    IntermediateEvent,
    BasicEvent,
    UndevelopedEvent,
    ConditioningEvent,
    InEvent,
    OutEvent
};

enum class GateType {
    AND,
    OR,
    NOT,
    XOR,
    NAND,
    NOR,
    PriorityAND,
    Inhibit,
    SequenceEnforcing
};

class Event
{
public:
    Event();
    Event(const QString &id, const QString &name, EventType type);
    ~Event();

    QString id() const;
    void setId(const QString &id);

    QString name() const;
    void setName(const QString &name);

    QString description() const;
    void setDescription(const QString &description);

    EventType type() const;
    void setType(EventType type);

    GateType gateType() const;
    void setGateType(GateType type);

    double probability() const;
    void setProbability(double probability);

    QString probabilityUnit() const;
    void setProbabilityUnit(const QString &unit);

    QList<QString> childEventIds() const;
    void setChildEventIds(const QList<QString> &childIds);
    void addChildEventId(const QString &childId);
    void removeChildEventId(const QString &childId);

    double positionX() const;
    void setPositionX(double x);

    double positionY() const;
    void setPositionY(double y);

    QJsonObject toJson() const;
    void fromJson(const QJsonObject &json);

    static QString eventTypeToString(EventType type);
    static EventType stringToEventType(const QString &str);

    static QString gateTypeToString(GateType type);
    static GateType stringToGateType(const QString &str);

private:
    QString m_id;
    QString m_name;
    QString m_description;
    EventType m_type;
    GateType m_gateType;
    double m_probability;
    QString m_probabilityUnit;
    QList<QString> m_childEventIds;
    double m_positionX;
    double m_positionY;
};

#endif // EVENT_H
