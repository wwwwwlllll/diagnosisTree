#ifndef PROJECTINFODIALOG_H
#define PROJECTINFODIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QDialogButtonBox>

#include "project.h"

/**
 * @brief 项目信息编辑对话框类
 * 
 * 该类用于创建和编辑FTA项目的基本信息，包括：
 * - 项目基本信息（名称、描述、版本、作者、公司）
 * - 设备信息（名称、型号、序列号）
 * 
 * 该对话框在新建项目时弹出，也可以在项目打开后通过菜单编辑项目信息。
 */
class ProjectInfoDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     * @param isNewProject 是否为新建项目（影响对话框标题和部分UI元素）
     */
    explicit ProjectInfoDialog(QWidget *parent = nullptr, bool isNewProject = true);
    
    /**
     * @brief 析构函数
     */
    ~ProjectInfoDialog();

    /**
     * @brief 从项目对象加载信息到对话框
     * @param project 项目对象的共享指针
     */
    void loadFromProject(const QSharedPointer<Project> &project);
    
    /**
     * @brief 将对话框中的信息保存到项目对象
     * @param project 项目对象的共享指针
     */
    void saveToProject(const QSharedPointer<Project> &project);

    /**
     * @brief 获取项目名称
     * @return 项目名称字符串
     */
    QString projectName() const;
    
    /**
     * @brief 获取项目描述
     * @return 项目描述字符串
     */
    QString projectDescription() const;
    
    /**
     * @brief 获取项目版本
     * @return 项目版本字符串
     */
    QString projectVersion() const;
    
    /**
     * @brief 获取作者
     * @return 作者字符串
     */
    QString projectAuthor() const;
    
    /**
     * @brief 获取公司
     * @return 公司字符串
     */
    QString projectCompany() const;
    
    /**
     * @brief 获取设备名称
     * @return 设备名称字符串
     */
    QString equipmentName() const;
    
    /**
     * @brief 获取设备型号
     * @return 设备型号字符串
     */
    QString equipmentModel() const;
    
    /**
     * @brief 获取设备序列号
     * @return 设备序列号字符串
     */
    QString equipmentSerial() const;

private slots:
    /**
     * @brief 检查输入是否有效
     * 
     * 检查必填字段是否已填写，启用/禁用确定按钮
     */
    void checkInputValidity();

private:
    /**
     * @brief 创建UI界面
     */
    void createUi();
    
    /**
     * @brief 创建项目基本信息分组框
     */
    void createProjectInfoGroup();
    
    /**
     * @brief 创建设备信息分组框
     */
    void createEquipmentInfoGroup();
    
    /**
     * @brief 创建按钮组
     */
    void createButtonBox();
    
    /**
     * @brief 连接信号和槽
     */
    void connectSignalsAndSlots();

    bool m_isNewProject;              ///< 是否为新建项目

    // UI组件
    QGroupBox *m_projectInfoGroup;    ///< 项目信息分组框
    QGroupBox *m_equipmentInfoGroup;  ///< 设备信息分组框
    QLineEdit *m_projectNameEdit;     ///< 项目名称输入框
    QTextEdit *m_projectDescriptionEdit; ///< 项目描述输入框
    QLineEdit *m_projectVersionEdit;  ///< 项目版本输入框
    QLineEdit *m_projectAuthorEdit;   ///< 作者输入框
    QLineEdit *m_projectCompanyEdit;  ///< 公司输入框
    
    QLineEdit *m_equipmentNameEdit;   ///< 设备名称输入框
    QLineEdit *m_equipmentModelEdit;  ///< 设备型号输入框
    QLineEdit *m_equipmentSerialEdit; ///< 设备序列号输入框
    
    QDialogButtonBox *m_buttonBox;    ///< 对话框按钮组
    QPushButton *m_okButton;          ///< 确定按钮
    QPushButton *m_cancelButton;      ///< 取消按钮
};

#endif // PROJECTINFODIALOG_H