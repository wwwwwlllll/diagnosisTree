#include "quantitativeanalysis.h"
#include <QDebug>
#include <cmath>
#include <limits>

ScientificNumber::ScientificNumber(double value)
    : mantissa(0.0)
    , exponent(0)
    , rawValue(value)
{
    if (value == 0.0 || std::isnan(value) || std::isinf(value)) {
        mantissa = 0.0;
        exponent = 0;
        return;
    }
    
    double absValue = std::fabs(value);
    
    if (absValue < std::numeric_limits<double>::min() || 
        absValue > std::numeric_limits<double>::max()) {
        mantissa = 0.0;
        exponent = 0;
        return;
    }
    
    exponent = static_cast<int>(std::floor(std::log10(absValue)));
    mantissa = absValue / std::pow(10.0, exponent);
    
    if (value < 0.0) {
        mantissa = -mantissa;
    }
    
    while (mantissa >= 10.0) {
        mantissa /= 10.0;
        exponent++;
    }
    while (std::fabs(mantissa) < 1.0 && mantissa != 0.0) {
        mantissa *= 10.0;
        exponent--;
    }
}

QString ScientificNumber::toString(int precision) const
{
    if (isZero()) {
        return "0";
    }
    
    if (exponent >= -4 && exponent <= 4) {
        return QString::number(rawValue, 'f', precision);
    }
    
    return QString("%1×10^%2")
        .arg(mantissa, 0, 'f', precision)
        .arg(exponent);
}

double ScientificNumber::toDouble() const
{
    return rawValue;
}

bool ScientificNumber::isValid() const
{
    return !std::isnan(rawValue) && !std::isinf(rawValue);
}

bool ScientificNumber::isZero() const
{
    return rawValue == 0.0 || NumberUtils::isNearZero(rawValue);
}

MinimalCutSetWithProbability::MinimalCutSetWithProbability(const MinimalCutSet &base)
    : MinimalCutSet(base)
    , probabilityValue(0.0)
    , rankByProbability(0)
{
}

QuantitativeAnalysis::QuantitativeAnalysis(QObject *parent)
    : QObject(parent)
{
}

QuantitativeAnalysis::~QuantitativeAnalysis()
{
}

QuantitativeAnalysisResult QuantitativeAnalysis::performAnalysis(
    const QualitativeAnalysisResult &qualitativeResult,
    const QSharedPointer<Project> &project)
{
    QuantitativeAnalysisResult result;
    result.analysisTime = QDateTime::currentDateTime();
    
    if (qualitativeResult.minimalCutSets.isEmpty()) {
        result.isValid = false;
        result.errorMessage = "没有有效的最小割集，请先执行定性分析。";
        return result;
    }
    
    if (!project) {
        result.isValid = false;
        result.errorMessage = "项目对象无效。";
        return result;
    }
    
    QMap<QString, double> allProbabilities = extractProbabilitiesFromProject(project);
    
    QMap<QString, double> validProbabilities;
    QList<QString> invalidIds;
    result.totalValidEvents = validateProbabilities(allProbabilities, &validProbabilities, &invalidIds);
    result.totalInvalidEvents = invalidIds.size();
    result.invalidEventIds = invalidIds;
    
    if (result.totalValidEvents == 0) {
        result.isValid = false;
        result.errorMessage = "没有有效的底事件概率。请确保至少有一个底事件设置了有效的概率值（0 < P < 1）。";
        return result;
    }
    
    QList<double> cutSetProbabilities;
    result.topEventProbabilityValue = calculateTopEventProbability(
        validProbabilities, 
        qualitativeResult.minimalCutSets,
        &cutSetProbabilities);
    result.topEventProbability = NumberUtils::toScientific(result.topEventProbabilityValue);
    
    for (int i = 0; i < qualitativeResult.minimalCutSets.size(); ++i) {
        const MinimalCutSet &cutSet = qualitativeResult.minimalCutSets[i];
        MinimalCutSetWithProbability cutSetWithProb(cutSet);
        
        if (i < cutSetProbabilities.size()) {
            cutSetWithProb.probabilityValue = cutSetProbabilities[i];
            cutSetWithProb.probability = NumberUtils::toScientific(cutSetProbabilities[i]);
        }
        
        result.cutSetsWithProbability.append(cutSetWithProb);
    }
    
    std::sort(result.cutSetsWithProbability.begin(), result.cutSetsWithProbability.end(),
        [](const MinimalCutSetWithProbability &a, const MinimalCutSetWithProbability &b) {
            return a.probabilityValue > b.probabilityValue;
        });
    for (int i = 0; i < result.cutSetsWithProbability.size(); ++i) {
        result.cutSetsWithProbability[i].rankByProbability = i + 1;
    }
    
    QSet<QString> allBasicEventIds;
    for (const MinimalCutSet &cutSet : qualitativeResult.minimalCutSets) {
        for (const QString &eventId : cutSet.basicEventIds) {
            allBasicEventIds.insert(eventId);
        }
    }
    
    QMap<QString, QString> eventIdToName;
    QMap<QString, QSharedPointer<Event>> allEvents = project->events();
    QMapIterator<QString, QSharedPointer<Event>> it(allEvents);
    while (it.hasNext()) {
        it.next();
        eventIdToName[it.key()] = it.value()->name();
    }
    
    for (const QString &eventId : allBasicEventIds) {
        if (!validProbabilities.contains(eventId)) {
            continue;
        }
        
        EventImportanceResult importanceResult;
        importanceResult.eventId = eventId;
        
        if (eventIdToName.contains(eventId)) {
            importanceResult.eventName = eventIdToName[eventId];
        } else {
            importanceResult.eventName = eventId;
        }
        
        importanceResult.eventProbability = validProbabilities[eventId];
        importanceResult.eventProbabilitySci = NumberUtils::toScientific(importanceResult.eventProbability);
        
        importanceResult.probabilityImportanceValue = calculateProbabilityImportance(
            eventId, validProbabilities, qualitativeResult.minimalCutSets, result.topEventProbabilityValue);
        importanceResult.probabilityImportance = NumberUtils::toScientific(importanceResult.probabilityImportanceValue);
        
        importanceResult.fvImportanceValue = calculateFvImportance(
            eventId, validProbabilities, qualitativeResult.minimalCutSets, result.topEventProbabilityValue);
        importanceResult.fvImportance = NumberUtils::toScientific(importanceResult.fvImportanceValue);
        
        importanceResult.criticalImportanceValue = calculateCriticalImportance(
            eventId, importanceResult.eventProbability, 
            importanceResult.probabilityImportanceValue, result.topEventProbabilityValue);
        importanceResult.criticalImportance = NumberUtils::toScientific(importanceResult.criticalImportanceValue);
        
        for (const MinimalCutSet &cutSet : qualitativeResult.minimalCutSets) {
            if (cutSet.basicEventIds.contains(eventId)) {
                importanceResult.containingCutSetNames.append(
                    cutSet.basicEventNames.join(" ∧ "));
            }
        }
        
        QStringList analysisParts;
        analysisParts.append(QString("该事件出现在 %1 个最小割集中").arg(importanceResult.containingCutSetNames.size()));
        
        if (importanceResult.fvImportanceValue > 0.5) {
            analysisParts.append("⚠ 高FV重要度：该事件对顶事件贡献超过50%");
        }
        
        importanceResult.importanceAnalysis = analysisParts.join("；");
        
        result.importanceResults.append(importanceResult);
    }
    
    std::sort(result.importanceResults.begin(), result.importanceResults.end(),
        [](const EventImportanceResult &a, const EventImportanceResult &b) {
            return a.probabilityImportanceValue > b.probabilityImportanceValue;
        });
    for (int i = 0; i < result.importanceResults.size(); ++i) {
        result.importanceResults[i].probabilityImportanceRank = i + 1;
    }
    
    std::sort(result.importanceResults.begin(), result.importanceResults.end(),
        [](const EventImportanceResult &a, const EventImportanceResult &b) {
            return a.fvImportanceValue > b.fvImportanceValue;
        });
    for (int i = 0; i < result.importanceResults.size(); ++i) {
        result.importanceResults[i].fvImportanceRank = i + 1;
    }
    
    std::sort(result.importanceResults.begin(), result.importanceResults.end(),
        [](const EventImportanceResult &a, const EventImportanceResult &b) {
            return a.criticalImportanceValue > b.criticalImportanceValue;
        });
    for (int i = 0; i < result.importanceResults.size(); ++i) {
        result.importanceResults[i].criticalImportanceRank = i + 1;
    }
    
    std::sort(result.importanceResults.begin(), result.importanceResults.end(),
        [](const EventImportanceResult &a, const EventImportanceResult &b) {
            if (!qFuzzyCompare(a.fvImportanceValue, b.fvImportanceValue)) {
                return a.fvImportanceValue > b.fvImportanceValue;
            }
            return a.probabilityImportanceValue > b.probabilityImportanceValue;
        });
    
    result.isValid = true;
    return result;
}

double QuantitativeAnalysis::calculateTopEventProbability(
    const QMap<QString, double> &probabilities,
    const QList<MinimalCutSet> &cutSets,
    QList<double> *cutSetProbabilities)
{
    if (cutSets.isEmpty()) {
        return 0.0;
    }
    
    double topProbability = 0.0;
    
    if (cutSetProbabilities) {
        cutSetProbabilities->clear();
    }
    
    for (const MinimalCutSet &cutSet : cutSets) {
        double cutSetProb = calculateCutSetProbability(cutSet, probabilities);
        
        if (cutSetProbabilities) {
            cutSetProbabilities->append(cutSetProb);
        }
        
        topProbability += cutSetProb;
    }
    
    if (topProbability > 1.0) {
        topProbability = 1.0;
    }
    
    return topProbability;
}

double QuantitativeAnalysis::calculateCutSetProbability(
    const MinimalCutSet &cutSet,
    const QMap<QString, double> &probabilities)
{
    if (cutSet.basicEventIds.isEmpty()) {
        return 0.0;
    }
    
    double probability = 1.0;
    
    for (const QString &eventId : cutSet.basicEventIds) {
        if (probabilities.contains(eventId)) {
            double eventProb = probabilities[eventId];
            if (eventProb <= 0.0 || NumberUtils::isNearZero(eventProb)) {
                return 0.0;
            }
            if (eventProb >= 1.0) {
                continue;
            }
            probability *= eventProb;
        } else {
            return 0.0;
        }
    }
    
    return probability;
}

double QuantitativeAnalysis::calculateProbabilityImportance(
    const QString &eventId,
    const QMap<QString, double> &probabilities,
    const QList<MinimalCutSet> &cutSets,
    double topEventProbability)
{
    Q_UNUSED(topEventProbability)
    
    QMap<QString, double> probWithEventOne = probabilities;
    probWithEventOne[eventId] = 1.0;
    double probGivenOne = calculateTopEventProbability(probWithEventOne, cutSets);
    
    double probGivenZero = calculateTopProbabilityWithoutEvent(eventId, probabilities, cutSets);
    
    return probGivenOne - probGivenZero;
}

double QuantitativeAnalysis::calculateFvImportance(
    const QString &eventId,
    const QMap<QString, double> &probabilities,
    const QList<MinimalCutSet> &cutSets,
    double topEventProbability)
{
    if (topEventProbability <= 0.0 || NumberUtils::isNearZero(topEventProbability)) {
        return 0.0;
    }
    
    double sumContaining = sumCutSetProbabilitiesContainingEvent(eventId, probabilities, cutSets);
    
    return sumContaining / topEventProbability;
}

double QuantitativeAnalysis::calculateCriticalImportance(
    const QString &eventId,
    double eventProbability,
    double probabilityImportance,
    double topEventProbability)
{
    Q_UNUSED(eventId)
    
    if (topEventProbability <= 0.0 || NumberUtils::isNearZero(topEventProbability)) {
        return 0.0;
    }
    
    if (eventProbability <= 0.0 || eventProbability >= 1.0) {
        return 0.0;
    }
    
    return (eventProbability / topEventProbability) * probabilityImportance;
}

int QuantitativeAnalysis::validateProbabilities(
    const QMap<QString, double> &probabilities,
    QMap<QString, double> *validProbabilities,
    QList<QString> *invalidEventIds)
{
    if (!validProbabilities) {
        return 0;
    }
    
    validProbabilities->clear();
    if (invalidEventIds) {
        invalidEventIds->clear();
    }
    
    int validCount = 0;
    
    QMapIterator<QString, double> it(probabilities);
    while (it.hasNext()) {
        it.next();
        
        if (isValidProbability(it.value())) {
            (*validProbabilities)[it.key()] = it.value();
            validCount++;
        } else {
            if (invalidEventIds) {
                invalidEventIds->append(it.key());
            }
        }
    }
    
    return validCount;
}

QMap<QString, double> QuantitativeAnalysis::extractProbabilitiesFromProject(
    const QSharedPointer<Project> &project)
{
    QMap<QString, double> probabilities;
    
    if (!project) {
        return probabilities;
    }
    
    QMap<QString, QSharedPointer<Event>> allEvents = project->events();
    QMapIterator<QString, QSharedPointer<Event>> it(allEvents);
    
    while (it.hasNext()) {
        it.next();
        QSharedPointer<Event> event = it.value();
        
        if (event->type() == EventType::BasicEvent || 
            event->type() == EventType::UndevelopedEvent) {
            double effectiveProb = event->calculateEffectiveProbability();
            probabilities[event->id()] = effectiveProb;
        }
    }
    
    return probabilities;
}

QString QuantitativeAnalysis::formatProbability(double value, int precision)
{
    if (value == 0.0 || NumberUtils::isNearZero(value)) {
        return "0";
    }
    
    ScientificNumber sci = NumberUtils::toScientific(value);
    return sci.toString(precision);
}

bool QuantitativeAnalysis::isValidProbability(double probability)
{
    if (std::isnan(probability) || std::isinf(probability)) {
        return false;
    }
    
    return (probability > 0.0 && probability < 1.0);
}

double QuantitativeAnalysis::sumCutSetProbabilitiesContainingEvent(
    const QString &eventId,
    const QMap<QString, double> &probabilities,
    const QList<MinimalCutSet> &cutSets)
{
    double sum = 0.0;
    
    for (const MinimalCutSet &cutSet : cutSets) {
        if (cutSet.basicEventIds.contains(eventId)) {
            sum += calculateCutSetProbability(cutSet, probabilities);
        }
    }
    
    return sum;
}

double QuantitativeAnalysis::calculateTopProbabilityWithoutEvent(
    const QString &eventId,
    const QMap<QString, double> &probabilities,
    const QList<MinimalCutSet> &cutSets)
{
    QList<MinimalCutSet> filteredCutSets;
    
    for (const MinimalCutSet &cutSet : cutSets) {
        if (!cutSet.basicEventIds.contains(eventId)) {
            filteredCutSets.append(cutSet);
        }
    }
    
    return calculateTopEventProbability(probabilities, filteredCutSets);
}

ScientificNumber NumberUtils::toScientific(double value)
{
    return ScientificNumber(value);
}

QString NumberUtils::scientificToString(const ScientificNumber &num, int precision)
{
    return num.toString(precision);
}

int NumberUtils::compare(const ScientificNumber &a, const ScientificNumber &b)
{
    if (a.isZero() && b.isZero()) return 0;
    if (a.isZero()) return -1;
    if (b.isZero()) return 1;
    
    if (a.exponent != b.exponent) {
        return a.exponent > b.exponent ? 1 : -1;
    }
    
    if (a.mantissa > b.mantissa) return 1;
    if (a.mantissa < b.mantissa) return -1;
    return 0;
}

bool NumberUtils::isNearZero(double value, double epsilon)
{
    return std::fabs(value) < epsilon;
}

double NumberUtils::safeLog10(double value)
{
    if (isNearZero(value)) {
        return -std::numeric_limits<double>::infinity();
    }
    return std::log10(value);
}
