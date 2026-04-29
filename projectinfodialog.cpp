#include "projectinfodialog.h"
#include <QRegExpValidator>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

ProjectInfoDialog::ProjectInfoDialog(QWidget *parent, bool isNewProject)
    : QDialog(parent)
    , m_isNewProject(isNewProject)
    , m_projectNameEdit(nullptr)
    , m_projectDescriptionEdit(nullptr)
    , m_projectVersionEdit(nullptr)
    , m_projectAuthorEdit(nullptr)
    , m_projectCompanyEdit(nullptr)
    , m_equipmentNameEdit(nullptr)
    , m_equipmentModelEdit(nullptr)
    , m_equipmentSerialEdit(nullptr)
    , m_buttonBox(nullptr)
    , m_okButton(nullptr)
    , m_cancelButton(nullptr)
{
    // 设置对话框标题
    if (m_isNewProject) {
        setWindowTitle(tr("New FTA Project"));
    } else {
        setWindowTitle(tr("Edit Project Information"));
    }
    
    // 设置对话框大小
    setMinimumSize(500, 450);
    setMaximumSize(600, 500);
    
    // 创建UI界面
    createUi();
    
    // 连接信号和槽
    connectSignalsAndSlots();
    
    // 初始化输入验证
    checkInputValidity();
}

ProjectInfoDialog::~ProjectInfoDialog()
{
}

void ProjectInfoDialog::loadFromProject(const QSharedPointer<Project> &project)
{
    if (!project) {
        return;
    }
    
    // 加载项目基本信息
    m_projectNameEdit->setText(project->name());
    m_projectDescriptionEdit->setText(project->description());
    m_projectVersionEdit->setText(project->version());
    m_projectAuthorEdit->setText(project->author());
    m_projectCompanyEdit->setText(project->company());
    
    // 加载设备信息
    m_equipmentNameEdit->setText(project->equipmentName());
    m_equipmentModelEdit->setText(project->equipmentModel());
    m_equipmentSerialEdit->setText(project->equipmentSerial());
}

void ProjectInfoDialog::saveToProject(const QSharedPointer<Project> &project)
{
    if (!project) {
        return;
    }
    
    // 保存项目基本信息
    project->setName(m_projectNameEdit->text().trimmed());
    project->setDescription(m_projectDescriptionEdit->toPlainText().trimmed());
    project->setVersion(m_projectVersionEdit->text().trimmed());
    project->setAuthor(m_projectAuthorEdit->text().trimmed());
    project->setCompany(m_projectCompanyEdit->text().trimmed());
    
    // 保存设备信息
    project->setEquipmentName(m_equipmentNameEdit->text().trimmed());
    project->setEquipmentModel(m_equipmentModelEdit->text().trimmed());
    project->setEquipmentSerial(m_equipmentSerialEdit->text().trimmed());
}

QString ProjectInfoDialog::projectName() const
{
    return m_projectNameEdit->text().trimmed();
}

QString ProjectInfoDialog::projectDescription() const
{
    return m_projectDescriptionEdit->toPlainText().trimmed();
}

QString ProjectInfoDialog::projectVersion() const
{
    return m_projectVersionEdit->text().trimmed();
}

QString ProjectInfoDialog::projectAuthor() const
{
    return m_projectAuthorEdit->text().trimmed();
}

QString ProjectInfoDialog::projectCompany() const
{
    return m_projectCompanyEdit->text().trimmed();
}

QString ProjectInfoDialog::equipmentName() const
{
    return m_equipmentNameEdit->text().trimmed();
}

QString ProjectInfoDialog::equipmentModel() const
{
    return m_equipmentModelEdit->text().trimmed();
}

QString ProjectInfoDialog::equipmentSerial() const
{
    return m_equipmentSerialEdit->text().trimmed();
}

void ProjectInfoDialog::checkInputValidity()
{
    // 项目名称为必填项
    bool isValid = !m_projectNameEdit->text().trimmed().isEmpty();
    
    // 启用/禁用确定按钮
    m_okButton->setEnabled(isValid);
}

void ProjectInfoDialog::createUi()
{
    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 创建项目基本信息分组
    createProjectInfoGroup();
    mainLayout->addWidget(m_projectInfoGroup);
    
    // 创建设备信息分组
    createEquipmentInfoGroup();
    mainLayout->addWidget(m_equipmentInfoGroup);
    
    // 添加弹簧
    mainLayout->addStretch();
    
    // 创建按钮组
    createButtonBox();
    mainLayout->addWidget(m_buttonBox);
    
    setLayout(mainLayout);
}

void ProjectInfoDialog::createProjectInfoGroup()
{
    m_projectInfoGroup = new QGroupBox(tr("Project Information"));
    QGridLayout *layout = new QGridLayout(m_projectInfoGroup);
    layout->setSpacing(10);
    layout->setContentsMargins(15, 15, 15, 15);
    
    int row = 0;
    
    // 项目名称（必填）
    layout->addWidget(new QLabel(tr("Project Name:") + " *"), row, 0);
    m_projectNameEdit = new QLineEdit();
    m_projectNameEdit->setPlaceholderText(tr("Enter project name"));
    m_projectNameEdit->setToolTip(tr("Required field. Enter a descriptive name for the FTA project."));
    layout->addWidget(m_projectNameEdit, row, 1);
    row++;
    
    // 项目描述
    layout->addWidget(new QLabel(tr("Description:")), row, 0);
    m_projectDescriptionEdit = new QTextEdit();
    m_projectDescriptionEdit->setPlaceholderText(tr("Enter project description"));
    m_projectDescriptionEdit->setMaximumHeight(80);
    layout->addWidget(m_projectDescriptionEdit, row, 1);
    row++;
    
    // 版本号
    layout->addWidget(new QLabel(tr("Version:")), row, 0);
    m_projectVersionEdit = new QLineEdit();
    m_projectVersionEdit->setText("1.0");
    m_projectVersionEdit->setPlaceholderText(tr("e.g., 1.0, 2.1.3"));
    layout->addWidget(m_projectVersionEdit, row, 1);
    row++;
    
    // 作者
    layout->addWidget(new QLabel(tr("Author:")), row, 0);
    m_projectAuthorEdit = new QLineEdit();
    m_projectAuthorEdit->setPlaceholderText(tr("Enter author name"));
    layout->addWidget(m_projectAuthorEdit, row, 1);
    row++;
    
    // 公司
    layout->addWidget(new QLabel(tr("Company:")), row, 0);
    m_projectCompanyEdit = new QLineEdit();
    m_projectCompanyEdit->setPlaceholderText(tr("Enter company name"));
    layout->addWidget(m_projectCompanyEdit, row, 1);
    row++;
    
    layout->setColumnStretch(1, 1);
}

void ProjectInfoDialog::createEquipmentInfoGroup()
{
    m_equipmentInfoGroup = new QGroupBox(tr("Equipment Information"));
    QGridLayout *layout = new QGridLayout(m_equipmentInfoGroup);
    layout->setSpacing(10);
    layout->setContentsMargins(15, 15, 15, 15);
    
    int row = 0;
    
    // 设备名称
    layout->addWidget(new QLabel(tr("Equipment Name:")), row, 0);
    m_equipmentNameEdit = new QLineEdit();
    m_equipmentNameEdit->setPlaceholderText(tr("e.g., Aircraft Engine, Hydraulic System"));
    layout->addWidget(m_equipmentNameEdit, row, 1);
    row++;
    
    // 设备型号
    layout->addWidget(new QLabel(tr("Model:")), row, 0);
    m_equipmentModelEdit = new QLineEdit();
    m_equipmentModelEdit->setPlaceholderText(tr("e.g., JT8D-219, MH-60R"));
    layout->addWidget(m_equipmentModelEdit, row, 1);
    row++;
    
    // 设备序列号
    layout->addWidget(new QLabel(tr("Serial Number:")), row, 0);
    m_equipmentSerialEdit = new QLineEdit();
    m_equipmentSerialEdit->setPlaceholderText(tr("e.g., SN-123456"));
    layout->addWidget(m_equipmentSerialEdit, row, 1);
    row++;
    
    layout->setColumnStretch(1, 1);
}

void ProjectInfoDialog::createButtonBox()
{
    m_buttonBox = new QDialogButtonBox();
    
    // 创建按钮
    m_okButton = new QPushButton(tr("&OK"));
    m_okButton->setDefault(true);
    
    m_cancelButton = new QPushButton(tr("&Cancel"));
    
    // 添加到按钮组
    m_buttonBox->addButton(m_okButton, QDialogButtonBox::AcceptRole);
    m_buttonBox->addButton(m_cancelButton, QDialogButtonBox::RejectRole);
    
    // 连接按钮信号
    connect(m_okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void ProjectInfoDialog::connectSignalsAndSlots()
{
    // 连接文本变化信号以验证输入
    connect(m_projectNameEdit, &QLineEdit::textChanged,
            this, &ProjectInfoDialog::checkInputValidity);
}