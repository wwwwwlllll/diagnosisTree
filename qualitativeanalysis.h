#ifndef QUALITATIVEANALYSIS_H
#define QUALITATIVEANALYSIS_H

#include <QObject>
#include <QList>
#include <QMap>
#include <QString>
#include <QSharedPointer>

#include "project.h"
#include "event.h"

class QualitativeAnalysis : public QObject
{
    Q_OBJECT

public:
    explicit QualitativeAnalysis(QObject *parent = nullptr);

    void setProject(const QSharedPointer<Project> &project);

    QList<QList<QString>> calculateMinimalCutSets();

    QList<QPair<QString, double>> calculateStructuralImportance();

    QList<QList<QString>> calculateMinimalPathSets();

    QList<QString> identifyWeakLinks();

    QString generateReportText();

private:
    QList<QList<QString>> expandExpression(const QString &expression);
    QString parseEventToExpression(const QString &eventId);
    QList<QList<QString>> minimizeCutSets(const QList<QList<QString>> &cutSets);
    bool isSubset(const QList<QString> &subset, const QList<QString> &superset);
    bool setsEqual(const QList<QString> &set1, const QList<QString> &set2);

    QSharedPointer<Project> m_project;
};

#endif // QUALITATIVEANALYSIS_H