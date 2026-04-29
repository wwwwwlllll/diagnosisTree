#ifndef QUANTITATIVEANALYSIS_H
#define QUANTITATIVEANALYSIS_H

#include <QObject>
#include <QList>
#include <QSet>
#include <QMap>
#include <QString>
#include <QSharedPointer>

#include "qualitativeanalysis.h"
#include "project.h"
#include "event.h"

/**
 * @brief 科学计数法表示的数值结构体
 * 
 * 用于存储极小或极大的数值，避免精度丢失。
 * mantissa × 10^exponent
 */
struct ScientificNumber {
    double mantissa;       ///< 尾数（1.0 ≤ mantissa < 10.0 或 0）
    int exponent;          ///< 指数
    double rawValue;       ///< 原始值（用于比较，可能有精度损失）
    
    ScientificNumber() : mantissa(0.0), exponent(0), rawValue(0.0) {}
    explicit ScientificNumber(double value);
    
    QString toString(int precision = 4) const;
    double toDouble() const;
    
    bool isValid() const;
    bool isZero() const;
};

/**
 * @brief 定量分析输入参数结构体
 * 
 * 传递给定量分析算法的纯输入参数。
 */
struct QuantitativeAnalysisInput {
    QMap<QString, double> basicEventProbabilities;  ///< 底事件ID到概率的映射
    QList<MinimalCutSet> minimalCutSets;             ///< 最小割集列表（来自定性分析）
    
    QuantitativeAnalysisInput() {}
};

/**
 * @brief 带概率的最小割集结构体
 * 
 * 扩展定性分析的MinimalCutSet，添加定量分析所需的概率字段。
 */
struct MinimalCutSetWithProbability : public MinimalCutSet {
    ScientificNumber probability;          ///< 该割集发生的概率（科学计数法）
    double probabilityValue;               ///< 该割集发生的概率（原始值）
    int rankByProbability;                 ///< 按概率排序的排名
    
    MinimalCutSetWithProbability() 
        : MinimalCutSet()
        , probabilityValue(0.0)
        , rankByProbability(0) {}
    
    explicit MinimalCutSetWithProbability(const MinimalCutSet &base);
};

/**
 * @brief 底事件重要度结果结构体
 * 
 * 包含三种重要度指标：概率重要度、FV重要度、关键重要度。
 */
struct EventImportanceResult {
    QString eventId;                        ///< 底事件ID
    QString eventName;                      ///< 底事件名称
    double eventProbability;                ///< 底事件概率
    ScientificNumber eventProbabilitySci;   ///< 底事件概率（科学计数法）
    
    ScientificNumber probabilityImportance;  ///< 概率重要度 I_P
    double probabilityImportanceValue;       ///< 概率重要度（原始值）
    int probabilityImportanceRank;           ///< 概率重要度排名
    
    ScientificNumber fvImportance;           ///< FV重要度（Fussell-Vesely）
    double fvImportanceValue;                ///< FV重要度（原始值）
    int fvImportanceRank;                    ///< FV重要度排名
    
    ScientificNumber criticalImportance;     ///< 关键重要度 I_C
    double criticalImportanceValue;          ///< 关键重要度（原始值）
    int criticalImportanceRank;              ///< 关键重要度排名
    
    QList<QString> containingCutSetNames;    ///< 包含该事件的割集名称列表
    QString importanceAnalysis;              ///< 重要度分析文本
    
    EventImportanceResult()
        : eventProbability(0.0)
        , probabilityImportanceValue(0.0)
        , probabilityImportanceRank(0)
        , fvImportanceValue(0.0)
        , fvImportanceRank(0)
        , criticalImportanceValue(0.0)
        , criticalImportanceRank(0) {}
};

/**
 * @brief 定量分析结果汇总结构体
 */
struct QuantitativeAnalysisResult {
    bool isValid;                            ///< 分析结果是否有效
    QString errorMessage;                    ///< 错误信息（如果无效）
    
    ScientificNumber topEventProbability;    ///< 顶事件概率（科学计数法）
    double topEventProbabilityValue;         ///< 顶事件概率（原始值）
    
    QList<MinimalCutSetWithProbability> cutSetsWithProbability;  ///< 带概率的最小割集列表
    
    QList<EventImportanceResult> importanceResults;  ///< 底事件重要度结果列表
    
    int totalValidEvents;                     ///< 有效底事件数（概率在(0,1)之间）
    int totalInvalidEvents;                   ///< 无效底事件数（概率为0或不在范围内）
    QList<QString> invalidEventIds;          ///< 无效事件ID列表
    
    QDateTime analysisTime;                   ///< 分析时间
    
    QuantitativeAnalysisResult()
        : isValid(false)
        , topEventProbabilityValue(0.0)
        , totalValidEvents(0)
        , totalInvalidEvents(0) {}
};

/**
 * @brief 定量分析算法类
 * 
 * 该类实现FTA（故障树分析）的定量分析功能，主要包括：
 * 1. 基于最小割集的一阶近似概率计算
 * 2. 三种重要度指标计算（概率重要度、FV重要度、关键重要度）
 * 3. 科学计数法支持，避免精度丢失
 * 
 * 算法说明：
 * - 顶事件概率计算：使用最小割集的一阶近似
 *   P(T) ≈ Σ P(C_i)，其中 C_i 是最小割集
 *   P(C_i) = Π P(x_j)，x_j 属于 C_i
 * 
 * - 概率重要度：使用差分法
 *   I_P(x_i) = P(T | x_i=1) - P(T | x_i=0)
 *   近似为：I_P(x_i) ≈ P(T 包含 x_i) - P(T 不包含 x_i)
 * 
 * - FV重要度：
 *   I_FV(x_i) = P(包含 x_i 的所有割集发生) / P(T)
 * 
 * - 关键重要度：
 *   I_C(x_i) = (P(x_i) / P(T)) * I_P(x_i)
 * 
 * 重要：所有核心算法均以纯函数方式实现，输入为：
 *   底事件概率字典 + 最小割集数组
 * 输出为：定量分析结果对象
 */
class QuantitativeAnalysis : public QObject
{
    Q_OBJECT

public:
    explicit QuantitativeAnalysis(QObject *parent = nullptr);
    ~QuantitativeAnalysis();

    /**
     * @brief 执行完整的定量分析
     * @param qualitativeResult 定性分析结果
     * @param project 项目对象（用于获取底事件概率）
     * @return 定量分析结果
     */
    QuantitativeAnalysisResult performAnalysis(
        const QualitativeAnalysisResult &qualitativeResult,
        const QSharedPointer<Project> &project);
    
    /**
     * @brief 纯函数：计算顶事件概率（一阶近似）
     * @param probabilities 底事件ID到概率的映射
     * @param cutSets 最小割集列表
     * @param[out] cutSetProbabilities 输出每个割集的概率
     * @return 顶事件概率
     */
    static double calculateTopEventProbability(
        const QMap<QString, double> &probabilities,
        const QList<MinimalCutSet> &cutSets,
        QList<double> *cutSetProbabilities = nullptr);
    
    /**
     * @brief 纯函数：计算单个割集的概率
     * @param cutSet 最小割集
     * @param probabilities 底事件ID到概率的映射
     * @return 割集概率
     */
    static double calculateCutSetProbability(
        const MinimalCutSet &cutSet,
        const QMap<QString, double> &probabilities);
    
    /**
     * @brief 纯函数：计算概率重要度
     * @param eventId 底事件ID
     * @param probabilities 底事件ID到概率的映射
     * @param cutSets 最小割集列表
     * @param topEventProbability 顶事件概率
     * @return 概率重要度 I_P
     */
    static double calculateProbabilityImportance(
        const QString &eventId,
        const QMap<QString, double> &probabilities,
        const QList<MinimalCutSet> &cutSets,
        double topEventProbability);
    
    /**
     * @brief 纯函数：计算FV重要度
     * @param eventId 底事件ID
     * @param probabilities 底事件ID到概率的映射
     * @param cutSets 最小割集列表
     * @param topEventProbability 顶事件概率
     * @return FV重要度
     */
    static double calculateFvImportance(
        const QString &eventId,
        const QMap<QString, double> &probabilities,
        const QList<MinimalCutSet> &cutSets,
        double topEventProbability);
    
    /**
     * @brief 纯函数：计算关键重要度
     * @param eventId 底事件ID
     * @param eventProbability 底事件概率
     * @param probabilityImportance 概率重要度
     * @param topEventProbability 顶事件概率
     * @return 关键重要度
     */
    static double calculateCriticalImportance(
        const QString &eventId,
        double eventProbability,
        double probabilityImportance,
        double topEventProbability);
    
    /**
     * @brief 纯函数：验证数据合法性
     * @param probabilities 底事件ID到概率的映射
     * @param[out] validProbabilities 输出合法的概率映射
     * @param[out] invalidEventIds 输出非法事件ID列表
     * @return 合法事件数量
     */
    static int validateProbabilities(
        const QMap<QString, double> &probabilities,
        QMap<QString, double> *validProbabilities,
        QList<QString> *invalidEventIds = nullptr);
    
    /**
     * @brief 从项目中提取所有底事件的概率
     * @param project 项目对象
     * @return 底事件ID到概率的映射
     */
    static QMap<QString, double> extractProbabilitiesFromProject(
        const QSharedPointer<Project> &project);
    
    /**
     * @brief 格式化概率值为字符串（支持科学计数法）
     * @param value 概率值
     * @param precision 精度
     * @return 格式化后的字符串
     */
    static QString formatProbability(double value, int precision = 4);
    
    /**
     * @brief 检查数值是否在有效概率范围内 (0, 1)
     * @param probability 概率值
     * @return 有效返回true
     */
    static bool isValidProbability(double probability);

private:
    /**
     * @brief 计算包含指定事件的所有割集的概率之和
     * @param eventId 事件ID
     * @param probabilities 概率映射
     * @param cutSets 割集列表
     * @return 概率和
     */
    static double sumCutSetProbabilitiesContainingEvent(
        const QString &eventId,
        const QMap<QString, double> &probabilities,
        const QList<MinimalCutSet> &cutSets);
    
    /**
     * @brief 计算不包含指定事件的顶事件概率
     * @param eventId 事件ID
     * @param probabilities 概率映射
     * @param cutSets 割集列表
     * @return 概率
     */
    static double calculateTopProbabilityWithoutEvent(
        const QString &eventId,
        const QMap<QString, double> &probabilities,
        const QList<MinimalCutSet> &cutSets);
};

/**
 * @brief 数值辅助类
 * 
 * 提供科学计数法相关的辅助函数。
 */
class NumberUtils {
public:
    /**
     * @brief 将double转换为科学计数法表示
     */
    static ScientificNumber toScientific(double value);
    
    /**
     * @brief 将科学计数法转换为字符串
     */
    static QString scientificToString(const ScientificNumber &num, int precision = 4);
    
    /**
     * @brief 比较两个科学计数法数值
     */
    static int compare(const ScientificNumber &a, const ScientificNumber &b);
    
    /**
     * @brief 检查值是否接近零
     */
    static bool isNearZero(double value, double epsilon = 1e-300);
    
    /**
     * @brief 安全的对数计算（处理接近零的值）
     */
    static double safeLog10(double value);
};

#endif // QUANTITATIVEANALYSIS_H
