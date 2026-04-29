#include "qualitativeanalysis.h"
#include <QDebug>

QualitativeAnalysis::QualitativeAnalysis(QObject *parent)
    : QObject(parent)
{
}

QualitativeAnalysis::~QualitativeAnalysis()
{
}

QualitativeAnalysisResult QualitativeAnalysis::performAnalysis(const QSharedPointer<Project> &project)
{
    QualitativeAnalysisResult result;
    
    if (!validateProject(project)) {
        return result;
    }
    
    QMap<QString, QString> basicEvents = getAllBasicEvents(project);
    result.totalBasicEvents = basicEvents.size();
    
    result.minimalCutSets = findMinimalCutSets(project);
    result.totalCutSets = result.minimalCutSets.size();
    
    if (!result.minimalCutSets.isEmpty()) {
        result.minCutSetOrder = result.minimalCutSets.first().order;
        result.maxCutSetOrder = result.minimalCutSets.first().order;
        
        for (const MinimalCutSet &cutSet : result.minimalCutSets) {
            if (cutSet.order < result.minCutSetOrder) {
                result.minCutSetOrder = cutSet.order;
            }
            if (cutSet.order > result.maxCutSetOrder) {
                result.maxCutSetOrder = cutSet.order;
            }
        }
    }
    
    result.importanceResults = calculateStructuralImportance(result.minimalCutSets, project);
    
    result.minimalPathSets = findMinimalPathSets(project);
    
    result.weakLinks = identifyWeakLinks(result.minimalCutSets, result.importanceResults, project);
    
    return result;
}

bool QualitativeAnalysis::validateProject(const QSharedPointer<Project> &project) const
{
    if (!project) {
        return false;
    }
    
    if (project->topEventId().isEmpty()) {
        return false;
    }
    
    QSharedPointer<Event> topEvent = project->event(project->topEventId());
    if (!topEvent) {
        return false;
    }
    
    return true;
}

QMap<QString, QString> QualitativeAnalysis::getAllBasicEvents(const QSharedPointer<Project> &project) const
{
    QMap<QString, QString> basicEvents;
    
    if (!project) {
        return basicEvents;
    }
    
    QMap<QString, QSharedPointer<Event>> allEvents = project->events();
    QMapIterator<QString, QSharedPointer<Event>> it(allEvents);
    
    while (it.hasNext()) {
        it.next();
        QSharedPointer<Event> event = it.value();
        if (event->type() == EventType::BasicEvent) {
            basicEvents[event->id()] = event->name();
        }
    }
    
    return basicEvents;
}

QList<MinimalCutSet> QualitativeAnalysis::findMinimalCutSets(const QSharedPointer<Project> &project)
{
    QList<MinimalCutSet> result;
    
    if (!validateProject(project)) {
        return result;
    }
    
    QSet<QSet<QString>> rawCutSets = fussellVeselyAlgorithm(project->topEventId(), project);
    
    QSet<QSet<QString>> minimalCutSets = removeNonMinimalCutSets(rawCutSets);
    
    QMap<QString, QString> basicEventNames = getAllBasicEvents(project);
    
    for (const QSet<QString> &cutSet : minimalCutSets) {
        MinimalCutSet mcs;
        mcs.order = cutSet.size();
        mcs.basicEventIds = cutSet;
        
        for (const QString &eventId : cutSet) {
            if (basicEventNames.contains(eventId)) {
                mcs.basicEventNames.append(basicEventNames[eventId]);
            } else {
                mcs.basicEventNames.append(eventId);
            }
        }
        
        mcs.riskLevel = determineRiskLevel(mcs.order);
        
        if (mcs.order == 1) {
            mcs.remarks = QString("单事件故障，风险极高，建议优先检查：%1")
                .arg(mcs.basicEventNames.join(", "));
        } else if (mcs.order == 2) {
            mcs.remarks = QString("双事件组合故障，需同时满足：%1")
                .arg(mcs.basicEventNames.join(" 和 "));
        } else {
            mcs.remarks = QString("%1阶组合故障，涉及多个事件").arg(mcs.order);
        }
        
        result.append(mcs);
    }
    
    std::sort(result.begin(), result.end(), 
        [](const MinimalCutSet &a, const MinimalCutSet &b) {
            return a.order < b.order;
        });
    
    return result;
}

QSet<QSet<QString>> QualitativeAnalysis::fussellVeselyAlgorithm(
    const QString &currentEventId,
    const QSharedPointer<Project> &project,
    const QSet<QString> &currentPath)
{
    QSet<QSet<QString>> result;
    
    QSharedPointer<Event> currentEvent = project->event(currentEventId);
    if (!currentEvent) {
        return result;
    }
    
    if (currentEvent->type() == EventType::BasicEvent || 
        currentEvent->type() == EventType::UndevelopedEvent) {
        QSet<QString> cutSet = currentPath;
        cutSet.insert(currentEventId);
        result.insert(cutSet);
        return result;
    }
    
    QList<QString> childIds = currentEvent->childEventIds();
    if (childIds.isEmpty()) {
        return result;
    }
    
    GateType gateType = currentEvent->gateType();
    
    if (gateType == GateType::OR) {
        for (const QString &childId : childIds) {
            QSet<QSet<QString>> childCutSets = fussellVeselyAlgorithm(childId, project, currentPath);
            for (const QSet<QString> &cutSet : childCutSets) {
                result.insert(cutSet);
            }
        }
    } else if (gateType == GateType::AND) {
        QList<QSet<QSet<QString>>> allChildCutSets;
        for (const QString &childId : childIds) {
            QSet<QSet<QString>> childCutSets = fussellVeselyAlgorithm(childId, project, currentPath);
            if (childCutSets.isEmpty()) {
                return result;
            }
            allChildCutSets.append(childCutSets);
        }
        
        result = QSet<QSet<QString>>();
        result.insert(QSet<QString>());
        
        for (const QSet<QSet<QString>> &childCutSets : allChildCutSets) {
            QSet<QSet<QString>> newResult;
            
            for (const QSet<QString> &existingSet : result) {
                for (const QSet<QString> &childSet : childCutSets) {
                    QSet<QString> combined = existingSet;
                    combined.unite(childSet);
                    combined.unite(currentPath);
                    newResult.insert(combined);
                }
            }
            
            result = newResult;
        }
    } else {
        for (const QString &childId : childIds) {
            QSet<QSet<QString>> childCutSets = fussellVeselyAlgorithm(childId, project, currentPath);
            for (const QSet<QString> &cutSet : childCutSets) {
                result.insert(cutSet);
            }
        }
    }
    
    return result;
}

QSet<QSet<QString>> QualitativeAnalysis::removeNonMinimalCutSets(const QSet<QSet<QString>> &cutSets)
{
    QSet<QSet<QString>> minimalCutSets;
    
    QList<QSet<QString>> sortedCutSets = cutSets.values();
    std::sort(sortedCutSets.begin(), sortedCutSets.end(),
        [](const QSet<QString> &a, const QSet<QString> &b) {
            return a.size() < b.size();
        });
    
    for (int i = 0; i < sortedCutSets.size(); ++i) {
        const QSet<QString> &cutSet = sortedCutSets[i];
        bool isMinimal = true;
        
        for (int j = 0; j < i; ++j) {
            if (isProperSubset(sortedCutSets[j], cutSet)) {
                isMinimal = false;
                break;
            }
        }
        
        if (isMinimal) {
            minimalCutSets.insert(cutSet);
        }
    }
    
    return minimalCutSets;
}

bool QualitativeAnalysis::isProperSubset(const QSet<QString> &set1, const QSet<QString> &set2) const
{
    if (set1.size() >= set2.size()) {
        return false;
    }
    
    for (const QString &item : set1) {
        if (!set2.contains(item)) {
            return false;
        }
    }
    
    return true;
}

QString QualitativeAnalysis::determineRiskLevel(int order) const
{
    if (order == 1) {
        return "高";
    } else if (order == 2) {
        return "中";
    } else {
        return "低";
    }
}

QList<StructuralImportanceResult> QualitativeAnalysis::calculateStructuralImportance(
    const QList<MinimalCutSet> &cutSets, 
    const QSharedPointer<Project> &project)
{
    QList<StructuralImportanceResult> results;
    
    if (cutSets.isEmpty() || !project) {
        return results;
    }
    
    QMap<QString, double> importanceScores;
    QMap<QString, int> occurrenceCounts;
    QMap<QString, QList<int>> cutSetOrders;
    
    for (const MinimalCutSet &cutSet : cutSets) {
        double weight = 1.0 / cutSet.order;
        
        for (const QString &eventId : cutSet.basicEventIds) {
            importanceScores[eventId] += weight;
            occurrenceCounts[eventId]++;
            cutSetOrders[eventId].append(cutSet.order);
        }
    }
    
    QMap<QString, QString> basicEventNames = getAllBasicEvents(project);
    
    QMapIterator<QString, double> it(importanceScores);
    while (it.hasNext()) {
        it.next();
        
        StructuralImportanceResult result;
        result.eventId = it.key();
        result.importanceScore = it.value();
        result.occurrenceCount = occurrenceCounts[it.key()];
        
        if (basicEventNames.contains(it.key())) {
            result.eventName = basicEventNames[it.key()];
        } else {
            result.eventName = it.key();
        }
        
        result.attributionAnalysis = generateAttributionAnalysis(result, cutSets);
        
        results.append(result);
    }
    
    std::sort(results.begin(), results.end(),
        [](const StructuralImportanceResult &a, const StructuralImportanceResult &b) {
            if (qFuzzyCompare(a.importanceScore, b.importanceScore)) {
                return a.occurrenceCount > b.occurrenceCount;
            }
            return a.importanceScore > b.importanceScore;
        });
    
    for (int i = 0; i < results.size(); ++i) {
        results[i].rank = i + 1;
    }
    
    return results;
}

QString QualitativeAnalysis::generateAttributionAnalysis(
    const StructuralImportanceResult &result,
    const QList<MinimalCutSet> &cutSets)
{
    QStringList analysis;
    
    analysis.append(QString("该事件在 %1 个最小割集中出现").arg(result.occurrenceCount));
    
    QList<int> orders;
    for (const MinimalCutSet &cutSet : cutSets) {
        if (cutSet.basicEventIds.contains(result.eventId)) {
            orders.append(cutSet.order);
        }
    }
    
    if (!orders.isEmpty()) {
        int minOrder = *std::min_element(orders.begin(), orders.end());
        int maxOrder = *std::max_element(orders.begin(), orders.end());
        
        if (minOrder == 1) {
            analysis.append("关键提示：该事件可单独导致顶事件发生（1阶割集）");
        }
        
        analysis.append(QString("涉及的割集阶数范围：%1 - %2阶").arg(minOrder).arg(maxOrder));
    }
    
    analysis.append(QString("综合重要度分值：%1").arg(result.importanceScore, 0, 'f', 2));
    
    return analysis.join("；");
}

GateType QualitativeAnalysis::getDualGateType(GateType originalGateType) const
{
    switch (originalGateType) {
        case GateType::AND:
            return GateType::OR;
        case GateType::OR:
            return GateType::AND;
        default:
            return originalGateType;
    }
}

QList<MinimalPathSet> QualitativeAnalysis::findMinimalPathSets(const QSharedPointer<Project> &project)
{
    QList<MinimalPathSet> result;
    
    if (!validateProject(project)) {
        return result;
    }
    
    QSet<QSet<QString>> rawPathSets = dualTreeAlgorithm(project->topEventId(), project);
    
    QSet<QSet<QString>> minimalPathSets = removeNonMinimalCutSets(rawPathSets);
    
    QMap<QString, QString> basicEventNames = getAllBasicEvents(project);
    
    for (const QSet<QString> &pathSet : minimalPathSets) {
        MinimalPathSet mps;
        mps.order = pathSet.size();
        mps.basicEventIds = pathSet;
        
        for (const QString &eventId : pathSet) {
            if (basicEventNames.contains(eventId)) {
                mps.basicEventNames.append(basicEventNames[eventId]);
            } else {
                mps.basicEventNames.append(eventId);
            }
        }
        
        mps.description = QString("保证顶事件不发生，需要确保以下%1个事件正常：%2")
            .arg(mps.order)
            .arg(mps.basicEventNames.join("、"));
        
        result.append(mps);
    }
    
    std::sort(result.begin(), result.end(),
        [](const MinimalPathSet &a, const MinimalPathSet &b) {
            return a.order < b.order;
        });
    
    return result;
}

QSet<QSet<QString>> QualitativeAnalysis::dualTreeAlgorithm(
    const QString &currentEventId,
    const QSharedPointer<Project> &project,
    const QSet<QString> &currentPath)
{
    QSet<QSet<QString>> result;
    
    QSharedPointer<Event> currentEvent = project->event(currentEventId);
    if (!currentEvent) {
        return result;
    }
    
    if (currentEvent->type() == EventType::BasicEvent || 
        currentEvent->type() == EventType::UndevelopedEvent) {
        QSet<QString> pathSet = currentPath;
        pathSet.insert(currentEventId);
        result.insert(pathSet);
        return result;
    }
    
    QList<QString> childIds = currentEvent->childEventIds();
    if (childIds.isEmpty()) {
        return result;
    }
    
    GateType originalGateType = currentEvent->gateType();
    GateType dualGateType = getDualGateType(originalGateType);
    
    if (dualGateType == GateType::OR) {
        for (const QString &childId : childIds) {
            QSet<QSet<QString>> childPathSets = dualTreeAlgorithm(childId, project, currentPath);
            for (const QSet<QString> &pathSet : childPathSets) {
                result.insert(pathSet);
            }
        }
    } else if (dualGateType == GateType::AND) {
        QList<QSet<QSet<QString>>> allChildPathSets;
        for (const QString &childId : childIds) {
            QSet<QSet<QString>> childPathSets = dualTreeAlgorithm(childId, project, currentPath);
            if (childPathSets.isEmpty()) {
                return result;
            }
            allChildPathSets.append(childPathSets);
        }
        
        result = QSet<QSet<QString>>();
        result.insert(QSet<QString>());
        
        for (const QSet<QSet<QString>> &childPathSets : allChildPathSets) {
            QSet<QSet<QString>> newResult;
            
            for (const QSet<QString> &existingSet : result) {
                for (const QSet<QString> &childSet : childPathSets) {
                    QSet<QString> combined = existingSet;
                    combined.unite(childSet);
                    combined.unite(currentPath);
                    newResult.insert(combined);
                }
            }
            
            result = newResult;
        }
    } else {
        for (const QString &childId : childIds) {
            QSet<QSet<QString>> childPathSets = dualTreeAlgorithm(childId, project, currentPath);
            for (const QSet<QString> &pathSet : childPathSets) {
                result.insert(pathSet);
            }
        }
    }
    
    return result;
}

QList<WeakLinkInfo> QualitativeAnalysis::identifyWeakLinks(
    const QList<MinimalCutSet> &cutSets,
    const QList<StructuralImportanceResult> &importanceResults,
    const QSharedPointer<Project> &project)
{
    QList<WeakLinkInfo> weakLinks;
    
    if (cutSets.isEmpty() || !project) {
        return weakLinks;
    }
    
    QMap<QString, StructuralImportanceResult> importanceMap;
    for (const StructuralImportanceResult &result : importanceResults) {
        importanceMap[result.eventId] = result;
    }
    
    for (const MinimalCutSet &cutSet : cutSets) {
        if (cutSet.order == 1) {
            for (const QString &eventId : cutSet.basicEventIds) {
                bool alreadyAdded = false;
                for (const WeakLinkInfo &info : weakLinks) {
                    if (info.eventId == eventId) {
                        alreadyAdded = true;
                        break;
                    }
                }
                
                if (!alreadyAdded) {
                    WeakLinkInfo info;
                    info.eventId = eventId;
                    info.eventName = cutSet.basicEventNames.isEmpty() ? 
                        eventId : cutSet.basicEventNames[0];
                    info.riskLevel = "高";
                    info.importanceScore = importanceMap.contains(eventId) ? 
                        importanceMap[eventId].importanceScore : 1.0;
                    info.suggestion = QString("该事件为单点故障源（1阶割集），"
                        "建议：1. 立即检查该部件状态；2. 考虑增加冗余设计；"
                        "3. 提高该部件的可靠性等级；4. 增加定期检测频率。");
                    
                    weakLinks.append(info);
                }
            }
        }
    }
    
    for (const StructuralImportanceResult &result : importanceResults) {
        if (result.rank <= 3) {
            bool alreadyAdded = false;
            for (const WeakLinkInfo &info : weakLinks) {
                if (info.eventId == result.eventId) {
                    alreadyAdded = true;
                    break;
                }
            }
            
            if (!alreadyAdded) {
                WeakLinkInfo info;
                info.eventId = result.eventId;
                info.eventName = result.eventName;
                info.riskLevel = result.rank <= 2 ? "中" : "低";
                info.importanceScore = result.importanceScore;
                info.suggestion = QString("该事件排名第%1，在%2个割集中出现。"
                    "建议：1. 关注该事件在关键割集中的作用；2. 评估其可靠性改进的成本效益；"
                    "3. 考虑与其他相关事件的组合风险。").arg(result.rank).arg(result.occurrenceCount);
                
                weakLinks.append(info);
            }
        }
    }
    
    std::sort(weakLinks.begin(), weakLinks.end(),
        [](const WeakLinkInfo &a, const WeakLinkInfo &b) {
            if (a.riskLevel == b.riskLevel) {
                return a.importanceScore > b.importanceScore;
            }
            if (a.riskLevel == "高") return true;
            if (b.riskLevel == "高") return false;
            if (a.riskLevel == "中") return true;
            return false;
        });
    
    return weakLinks;
}
