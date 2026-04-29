#ifndef QUALITATIVEANALYSIS_H
#define QUALITATIVEANALYSIS_H

#include <QObject>
#include <QList>
#include <QSet>
#include <QMap>
#include <QString>
#include <QSharedPointer>

#include "project.h"
#include "event.h"

/**
 * @brief 最小割集结构体
 * 
 * 最小割集是导致顶事件发生的最小底事件集合。
 * 阶数越小，风险越高。
 */
struct MinimalCutSet {
    int order;                              ///< 割集阶数（包含的底事件数量）
    QSet<QString> basicEventIds;           ///< 包含的底事件ID集合
    QList<QString> basicEventNames;        ///< 包含的底事件名称列表
    QString riskLevel;                      ///< 风险等级判定（高/中/低）
    QString remarks;                        ///< 备注信息
    
    MinimalCutSet() : order(0) {}
};

/**
 * @brief 结构重要度结果结构体
 * 
 * 基于最小割集计算的底事件结构重要度。
 * 阶数越小越关键，同阶数下在更多割集中出现的底事件更关键。
 */
struct StructuralImportanceResult {
    int rank;                               ///< 排名
    QString eventId;                        ///< 底事件ID
    QString eventName;                      ///< 底事件名称
    double importanceScore;                 ///< 结构重要度系数（定性分值）
    int occurrenceCount;                    ///< 在割集中出现的次数
    QString attributionAnalysis;            ///< 重要性归因分析
    
    StructuralImportanceResult() 
        : rank(0), importanceScore(0.0), occurrenceCount(0) {}
};

/**
 * @brief 最小径集结构体
 * 
 * 最小径集是保证顶事件不发生的最小底事件集合。
 */
struct MinimalPathSet {
    int order;                              ///< 径集阶数
    QSet<QString> basicEventIds;           ///< 包含的底事件ID集合
    QList<QString> basicEventNames;        ///< 包含的底事件名称列表
    QString description;                    ///< 描述
    
    MinimalPathSet() : order(0) {}
};

/**
 * @brief 薄弱环节信息结构体
 * 
 * 基于最小割集和结构重要度识别的系统薄弱环节。
 */
struct WeakLinkInfo {
    QString eventId;                        ///< 事件ID
    QString eventName;                      ///< 事件名称
    QString riskLevel;                      ///< 风险等级
    QString suggestion;                     ///< 改进建议
    double importanceScore;                 ///< 重要度分值
    
    WeakLinkInfo() : importanceScore(0.0) {}
};

/**
 * @brief 定性分析结果汇总结构体
 */
struct QualitativeAnalysisResult {
    QList<MinimalCutSet> minimalCutSets;           ///< 最小割集列表
    QList<StructuralImportanceResult> importanceResults;  ///< 结构重要度结果
    QList<MinimalPathSet> minimalPathSets;         ///< 最小径集列表
    QList<WeakLinkInfo> weakLinks;                  ///< 薄弱环节列表
    
    int totalBasicEvents;                           ///< 总底事件数
    int totalCutSets;                               ///< 最小割集总数
    int minCutSetOrder;                             ///< 最小割集最小阶数
    int maxCutSetOrder;                             ///< 最小割集最大阶数
    
    QualitativeAnalysisResult() 
        : totalBasicEvents(0)
        , totalCutSets(0)
        , minCutSetOrder(0)
        , maxCutSetOrder(0) {}
};

/**
 * @brief 定性分析类
 * 
 * 该类实现FTA（故障树分析）的定性分析功能，主要包括：
 * 1. 最小割集的求解（使用Fussell-Vesely算法）
 * 2. 基于最小割集的结构重要度排序
 * 3. 最小径集的求解（通过对偶树方法）
 * 4. 薄弱环节的识别与提示
 * 
 * 算法说明：
 * - 最小割集：从顶事件开始，自上而下逐层分解，
 *   OR门增加割集数量，AND门增加割集阶数。
 * - 结构重要度：采用近似计算方法，对每个包含该事件的割集，
 *   权重为1除以阶数，然后求和得到综合分值。
 * - 最小径集：通过构建对偶树（OR门与AND门互换），
 *   求解对偶树的最小割集即为原树的最小径集。
 */
class QualitativeAnalysis : public QObject
{
    Q_OBJECT

public:
    explicit QualitativeAnalysis(QObject *parent = nullptr);
    ~QualitativeAnalysis();

    /**
     * @brief 执行完整的定性分析
     * @param project 项目对象
     * @return 定性分析结果
     */
    QualitativeAnalysisResult performAnalysis(const QSharedPointer<Project> &project);
    
    /**
     * @brief 求解最小割集
     * @param project 项目对象
     * @return 最小割集列表
     */
    QList<MinimalCutSet> findMinimalCutSets(const QSharedPointer<Project> &project);
    
    /**
     * @brief 计算结构重要度
     * @param cutSets 最小割集列表
     * @param project 项目对象
     * @return 结构重要度结果列表（已排序）
     */
    QList<StructuralImportanceResult> calculateStructuralImportance(
        const QList<MinimalCutSet> &cutSets, 
        const QSharedPointer<Project> &project);
    
    /**
     * @brief 求解最小径集
     * @param project 项目对象
     * @return 最小径集列表
     */
    QList<MinimalPathSet> findMinimalPathSets(const QSharedPointer<Project> &project);
    
    /**
     * @brief 识别薄弱环节
     * @param cutSets 最小割集列表
     * @param importanceResults 结构重要度结果
     * @param project 项目对象
     * @return 薄弱环节列表
     */
    QList<WeakLinkInfo> identifyWeakLinks(
        const QList<MinimalCutSet> &cutSets,
        const QList<StructuralImportanceResult> &importanceResults,
        const QSharedPointer<Project> &project);
    
    /**
     * @brief 根据阶数判定风险等级
     * @param order 割集阶数
     * @return 风险等级字符串（高/中/低）
     */
    QString determineRiskLevel(int order) const;
    
    /**
     * @brief 生成重要性归因分析文本
     * @param result 结构重要度结果
     * @param cutSets 最小割集列表
     * @return 归因分析文本
     */
    QString generateAttributionAnalysis(
        const StructuralImportanceResult &result,
        const QList<MinimalCutSet> &cutSets);

private:
    /**
     * @brief 检查项目是否有效（有顶事件）
     * @param project 项目对象
     * @return 有效返回true
     */
    bool validateProject(const QSharedPointer<Project> &project) const;
    
    /**
     * @brief 获取所有底事件
     * @param project 项目对象
     * @return 底事件ID到名称的映射
     */
    QMap<QString, QString> getAllBasicEvents(const QSharedPointer<Project> &project) const;
    
    /**
     * @brief Fussell-Vesely算法求解最小割集
     * @param currentEventId 当前事件ID
     * @param project 项目对象
     * @param currentPath 当前路径（用于递归）
     * @return 割集集合
     */
    QSet<QSet<QString>> fussellVeselyAlgorithm(
        const QString &currentEventId,
        const QSharedPointer<Project> &project,
        const QSet<QString> &currentPath = QSet<QString>());
    
    /**
     * @brief 移除非最小割集（吸收化简）
     * @param cutSets 原始割集集合
     * @return 最小割集集合
     */
    QSet<QSet<QString>> removeNonMinimalCutSets(const QSet<QSet<QString>> &cutSets);
    
    /**
     * @brief 检查一个集合是否是另一个集合的子集
     * @param set1 集合1
     * @param set2 集合2
     * @return set1是set2的真子集返回true
     */
    bool isProperSubset(const QSet<QString> &set1, const QSet<QString> &set2) const;
    
    /**
     * @brief 构建对偶树的门类型映射
     * @param originalGateType 原门类型
     * @return 对偶门类型
     */
    GateType getDualGateType(GateType originalGateType) const;
    
    /**
     * @brief 使用对偶树方法求解最小径集
     * @param currentEventId 当前事件ID
     * @param project 项目对象
     * @param currentPath 当前路径
     * @return 径集集合
     */
    QSet<QSet<QString>> dualTreeAlgorithm(
        const QString &currentEventId,
        const QSharedPointer<Project> &project,
        const QSet<QString> &currentPath = QSet<QString>());
};

#endif // QUALITATIVEANALYSIS_H
