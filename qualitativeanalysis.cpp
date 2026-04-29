#include "qualitativeanalysis.h"
#include <QDebug>
#include <algorithm>

QualitativeAnalysis::QualitativeAnalysis(QObject *parent)
    : QObject(parent)
{
}

void QualitativeAnalysis::setProject(const QSharedPointer<Project> &project)
{
    m_project = project;
}

QList<QList<QString>> QualitativeAnalysis::calculateMinimalCutSets()
{
    if (!m_project || m_project->topEventId().isEmpty()) {
        return QList<QList<QString>>();
    }

    QString topEventId = m_project->topEventId();
    QString expression = parseEventToExpression(topEventId);
    QList<QList<QString>> cutSets = expandExpression(expression);
    return minimizeCutSets(cutSets);
}

QString QualitativeAnalysis::parseEventToExpression(const QString &eventId)
{
    QSharedPointer<Event> event = m_project->event(eventId);
    if (!event) {
        return QString();
    }

    if (event->type() == EventType::BasicEvent || 
        event->type() == EventType::UndevelopedEvent) {
        return event->id();
    }

    QStringList childExpressions;
    for (const QString &childId : event->childEventIds()) {
        QString childExpr = parseEventToExpression(childId);
        if (!childExpr.isEmpty()) {
            childExpressions.append(childExpr);
        }
    }

    if (childExpressions.isEmpty()) {
        return QString();
    }

    GateType gateType = event->gateType();
    if (gateType == GateType::AND) {
        return "(" + childExpressions.join(" * ") + ")";
    } else if (gateType == GateType::OR) {
        return "(" + childExpressions.join(" + ") + ")";
    } else if (gateType == GateType::NOT) {
        if (!childExpressions.isEmpty()) {
            return "(NOT " + childExpressions.first() + ")";
        }
    } else if (gateType == GateType::XOR) {
        return "(" + childExpressions.join(" XOR ") + ")";
    } else {
        return "(" + childExpressions.join(" + ") + ")";
    }

    return QString();
}

QList<QList<QString>> QualitativeAnalysis::expandExpression(const QString &expression)
{
    QList<QList<QString>> result;

    QString expr = expression.simplified();
    if (expr.isEmpty()) {
        return result;
    }

    if (!expr.contains('(') && !expr.contains(')') && 
        !expr.contains('+') && !expr.contains('*')) {
        QList<QString> singleSet;
        singleSet.append(expr);
        result.append(singleSet);
        return result;
    }

    int depth = 0;
    int orPos = -1;
    bool inNot = false;

    for (int i = 0; i < expr.size(); ++i) {
        QChar c = expr[i];
        if (c == '(') depth++;
        else if (c == ')') depth--;
        else if (c == '+' && depth == 0 && !inNot) {
            orPos = i;
            break;
        }
        else if (i > 0 && expr.mid(i-1, 4) == "NOT ") {
            inNot = true;
        }
        else if (inNot && c == ' ') {
            inNot = false;
        }
    }

    if (orPos > 0) {
        QString left = expr.left(orPos).simplified();
        QString right = expr.mid(orPos + 1).simplified();

        QList<QList<QString>> leftSets = expandExpression(left);
        QList<QList<QString>> rightSets = expandExpression(right);

        for (const QList<QString> &set : leftSets) {
            result.append(set);
        }
        for (const QList<QString> &set : rightSets) {
            result.append(set);
        }
    } else {
        int depth = 0;
        int andPos = -1;

        for (int i = 0; i < expr.size(); ++i) {
            QChar c = expr[i];
            if (c == '(') depth++;
            else if (c == ')') depth--;
            else if (c == '*' && depth == 0) {
                andPos = i;
                break;
            }
        }

        if (andPos > 0) {
            QString left = expr.left(andPos).simplified();
            QString right = expr.mid(andPos + 1).simplified();

            QList<QList<QString>> leftSets = expandExpression(left);
            QList<QList<QString>> rightSets = expandExpression(right);

            for (const QList<QString> &leftSet : leftSets) {
                for (const QList<QString> &rightSet : rightSets) {
                    QList<QString> combined = leftSet;
                    for (const QString &item : rightSet) {
                        if (!combined.contains(item)) {
                            combined.append(item);
                        }
                    }
                    std::sort(combined.begin(), combined.end());
                    result.append(combined);
                }
            }
        } else {
            if (expr.startsWith('(') && expr.endsWith(')')) {
                return expandExpression(expr.mid(1, expr.size() - 2));
            } else {
                QList<QString> singleSet;
                singleSet.append(expr);
                result.append(singleSet);
            }
        }
    }

    return result;
}

QList<QList<QString>> QualitativeAnalysis::minimizeCutSets(const QList<QList<QString>> &cutSets)
{
    QList<QList<QString>> result = cutSets;

    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = result.size() - 1; i >= 0; --i) {
            for (int j = result.size() - 1; j >= 0; --j) {
                if (i != j && isSubset(result[i], result[j])) {
                    result.removeAt(j);
                    changed = true;
                    break;
                }
            }
            if (changed) break;
        }
    }

    for (int i = 0; i < result.size(); ++i) {
        std::sort(result[i].begin(), result[i].end());
    }

    std::sort(result.begin(), result.end(), [](const QList<QString> &a, const QList<QString> &b) {
        if (a.size() != b.size()) {
            return a.size() < b.size();
        }
        return a < b;
    });

    return result;
}

bool QualitativeAnalysis::isSubset(const QList<QString> &subset, const QList<QString> &superset)
{
    for (const QString &item : subset) {
        if (!superset.contains(item)) {
            return false;
        }
    }
    return true;
}

bool QualitativeAnalysis::setsEqual(const QList<QString> &set1, const QList<QString> &set2)
{
    if (set1.size() != set2.size()) return false;
    for (const QString &item : set1) {
        if (!set2.contains(item)) return false;
    }
    return true;
}

QList<QPair<QString, double>> QualitativeAnalysis::calculateStructuralImportance()
{
    QList<QList<QString>> cutSets = calculateMinimalCutSets();
    QMap<QString, double> importanceScores;
    QMap<QString, int> eventCounts;

    for (const QList<QString> &cutSet : cutSets) {
        int order = cutSet.size();
        double weight = 1.0 / order;
        for (const QString &eventId : cutSet) {
            importanceScores[eventId] += weight;
            eventCounts[eventId]++;
        }
    }

    QList<QPair<QString, double>> result;
    for (auto it = importanceScores.begin(); it != importanceScores.end(); ++it) {
        result.append(qMakePair(it.key(), it.value()));
    }

    std::sort(result.begin(), result.end(), [](const QPair<QString, double> &a, const QPair<QString, double> &b) {
        return a.second > b.second;
    });

    return result;
}

QList<QList<QString>> QualitativeAnalysis::calculateMinimalPathSets()
{
    if (!m_project || m_project->topEventId().isEmpty()) {
        return QList<QList<QString>>();
    }

    QString topEventId = m_project->topEventId();
    QString expression = parseEventToExpression(topEventId);

    QString dualExpr = expression;
    dualExpr.replace("*", "#");
    dualExpr.replace("+", "*");
    dualExpr.replace("#", "+");

    QList<QList<QString>> pathSets = expandExpression(dualExpr);
    return minimizeCutSets(pathSets);
}

QList<QString> QualitativeAnalysis::identifyWeakLinks()
{
    QList<QPair<QString, double>> importance = calculateStructuralImportance();
    QList<QString> weakLinks;

    if (importance.isEmpty()) {
        return weakLinks;
    }

    double maxScore = importance.first().second;
    double threshold = maxScore * 0.7;

    for (const QPair<QString, double> &pair : importance) {
        if (pair.second >= threshold) {
            weakLinks.append(pair.first);
        }
    }

    return weakLinks;
}

QString QualitativeAnalysis::generateReportText()
{
    QString report;

    report += "=== FTA 定性分析报告 ===\n\n";
    report += "项目名称: " + (m_project ? m_project->name() : "未知") + "\n";
    report += "设备名称: " + (m_project ? m_project->equipmentName() : "未知") + "\n";
    report += "分析时间: " + QDateTime::currentDateTime().toString(Qt::ISODate) + "\n\n";

    QList<QList<QString>> cutSets = calculateMinimalCutSets();
    report += "1. 最小割集分析\n";
    report += "----------------\n";
    if (cutSets.isEmpty()) {
        report += "未找到最小割集\n";
    } else {
        int index = 1;
        for (const QList<QString> &cutSet : cutSets) {
            report += QString("割集 %1 (阶数: %2): ").arg(index++).arg(cutSet.size());
            QStringList eventNames;
            for (const QString &eventId : cutSet) {
                QSharedPointer<Event> event = m_project->event(eventId);
                if (event) {
                    eventNames.append(event->name());
                } else {
                    eventNames.append(eventId);
                }
            }
            report += eventNames.join(", ") + "\n";
        }
    }
    report += "\n";

    QList<QPair<QString, double>> importance = calculateStructuralImportance();
    report += "2. 结构重要度排序\n";
    report += "----------------\n";
    if (importance.isEmpty()) {
        report += "无法计算结构重要度\n";
    } else {
        int index = 1;
        for (const QPair<QString, double> &pair : importance) {
            QSharedPointer<Event> event = m_project->event(pair.first);
            QString eventName = event ? event->name() : pair.first;
            report += QString("%1. %2 (分值: %3)\n").arg(index++).arg(eventName).arg(pair.second, 0, 'f', 4);
        }
    }
    report += "\n";

    QList<QList<QString>> pathSets = calculateMinimalPathSets();
    report += "3. 最小径集分析\n";
    report += "----------------\n";
    if (pathSets.isEmpty()) {
        report += "未找到最小径集\n";
    } else {
        int index = 1;
        for (const QList<QString> &pathSet : pathSets) {
            report += QString("径集 %1 (阶数: %2): ").arg(index++).arg(pathSet.size());
            QStringList eventNames;
            for (const QString &eventId : pathSet) {
                QSharedPointer<Event> event = m_project->event(eventId);
                if (event) {
                    eventNames.append(event->name());
                } else {
                    eventNames.append(eventId);
                }
            }
            report += eventNames.join(", ") + "\n";
        }
    }
    report += "\n";

    QList<QString> weakLinks = identifyWeakLinks();
    report += "4. 薄弱环节提示\n";
    report += "----------------\n";
    if (weakLinks.isEmpty()) {
        report += "未识别到薄弱环节\n";
    } else {
        report += "以下底事件被识别为薄弱环节（结构重要度较高）:\n";
        for (const QString &eventId : weakLinks) {
            QSharedPointer<Event> event = m_project->event(eventId);
            QString eventName = event ? event->name() : eventId;
            report += "  - " + eventName + "\n";
        }
        report += "\n建议对上述薄弱环节进行重点关注和改进。\n";
    }

    return report;
}