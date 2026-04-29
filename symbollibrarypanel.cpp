#include "symbollibrarypanel.h"
#include <QSpacerItem>

SymbolLibraryPanel::SymbolLibraryPanel(QWidget *parent)
    : QWidget(parent)
    , m_project(nullptr)
    , m_mainLayout(nullptr)
    , m_scrollArea(nullptr)
    , m_scrollWidget(nullptr)
    , m_scrollLayout(nullptr)
    , m_eventsGroup(nullptr)
    , m_eventsLayout(nullptr)
    , m_gatesGroup(nullptr)
    , m_gatesLayout(nullptr)
{
    // 创建UI界面
    createUi();
}

SymbolLibraryPanel::~SymbolLibraryPanel()
{
}

void SymbolLibraryPanel::setProject(const QSharedPointer<Project> &project)
{
    m_project = project;
    refresh();
}

void SymbolLibraryPanel::clearProject()
{
    m_project.clear();
}

void SymbolLibraryPanel::refresh()
{
    // 符号库是静态的，不需要根据项目刷新
    // 但可以在这里添加项目相关的符号（如果需要）
}

void SymbolLibraryPanel::createUi()
{
    // 主布局
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setSpacing(5);
    m_mainLayout->setContentsMargins(5, 5, 5, 5);
    
    // 创建滚动区域
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    // 创建滚动内容部件
    m_scrollWidget = new QWidget();
    m_scrollLayout = new QVBoxLayout(m_scrollWidget);
    m_scrollLayout->setSpacing(10);
    m_scrollLayout->setContentsMargins(5, 5, 5, 5);
    
    // 创建事件类型符号组
    createEventSymbolsGroup();
    
    // 创建逻辑门符号组
    createGateSymbolsGroup();
    
    // 添加垂直弹簧，使符号项靠上显示
    m_scrollLayout->addStretch();
    
    // 设置滚动区域的部件
    m_scrollArea->setWidget(m_scrollWidget);
    
    // 将滚动区域添加到主布局
    m_mainLayout->addWidget(m_scrollArea);
    
    setLayout(m_mainLayout);
}

void SymbolLibraryPanel::createEventSymbolsGroup()
{
    // 创建事件类型分组框
    m_eventsGroup = new QGroupBox(tr("Event Types"), m_scrollWidget);
    m_eventsLayout = new QGridLayout(m_eventsGroup);
    m_eventsLayout->setSpacing(5);
    m_eventsLayout->setContentsMargins(5, 5, 5, 5);
    
    // 添加事件类型符号
    int row = 0;
    int col = 0;
    
    // 顶事件
    SymbolLibraryItem *topEvent = createSymbolItem(
        SymbolLibraryItem::SymbolType::TopEvent, tr("Top Event"));
    m_eventsLayout->addWidget(topEvent, row, col++);
    
    // 中间事件
    SymbolLibraryItem *intermediateEvent = createSymbolItem(
        SymbolLibraryItem::SymbolType::IntermediateEvent, tr("Intermediate"));
    m_eventsLayout->addWidget(intermediateEvent, row, col++);
    
    // 换行
    row++;
    col = 0;
    
    // 基本事件
    SymbolLibraryItem *basicEvent = createSymbolItem(
        SymbolLibraryItem::SymbolType::BasicEvent, tr("Basic Event"));
    m_eventsLayout->addWidget(basicEvent, row, col++);
    
    // 未展开事件
    SymbolLibraryItem *undevelopedEvent = createSymbolItem(
        SymbolLibraryItem::SymbolType::UndevelopedEvent, tr("Undeveloped"));
    m_eventsLayout->addWidget(undevelopedEvent, row, col++);
    
    // 添加到滚动布局
    m_scrollLayout->addWidget(m_eventsGroup);
}

void SymbolLibraryPanel::createGateSymbolsGroup()
{
    // 创建逻辑门分组框
    m_gatesGroup = new QGroupBox(tr("Logic Gates"), m_scrollWidget);
    m_gatesLayout = new QGridLayout(m_gatesGroup);
    m_gatesLayout->setSpacing(5);
    m_gatesLayout->setContentsMargins(5, 5, 5, 5);
    
    // 添加逻辑门符号
    int row = 0;
    int col = 0;
    
    // AND门
    SymbolLibraryItem *gateAND = createSymbolItem(
        SymbolLibraryItem::SymbolType::GateAND, tr("AND Gate"));
    m_gatesLayout->addWidget(gateAND, row, col++);
    
    // OR门
    SymbolLibraryItem *gateOR = createSymbolItem(
        SymbolLibraryItem::SymbolType::GateOR, tr("OR Gate"));
    m_gatesLayout->addWidget(gateOR, row, col++);
    
    // 换行
    row++;
    col = 0;
    
    // NOT门
    SymbolLibraryItem *gateNOT = createSymbolItem(
        SymbolLibraryItem::SymbolType::GateNOT, tr("NOT Gate"));
    m_gatesLayout->addWidget(gateNOT, row, col++);
    
    // XOR门
    SymbolLibraryItem *gateXOR = createSymbolItem(
        SymbolLibraryItem::SymbolType::GateXOR, tr("XOR Gate"));
    m_gatesLayout->addWidget(gateXOR, row, col++);
    
    // 换行
    row++;
    col = 0;
    
    // NAND门
    SymbolLibraryItem *gateNAND = createSymbolItem(
        SymbolLibraryItem::SymbolType::GateNAND, tr("NAND Gate"));
    m_gatesLayout->addWidget(gateNAND, row, col++);
    
    // NOR门
    SymbolLibraryItem *gateNOR = createSymbolItem(
        SymbolLibraryItem::SymbolType::GateNOR, tr("NOR Gate"));
    m_gatesLayout->addWidget(gateNOR, row, col++);
    
    // 换行
    row++;
    col = 0;
    
    // 优先与门
    SymbolLibraryItem *gatePriorityAND = createSymbolItem(
        SymbolLibraryItem::SymbolType::GatePriorityAND, tr("Priority AND"));
    m_gatesLayout->addWidget(gatePriorityAND, row, col++);
    
    // 禁门
    SymbolLibraryItem *gateInhibit = createSymbolItem(
        SymbolLibraryItem::SymbolType::GateInhibit, tr("Inhibit Gate"));
    m_gatesLayout->addWidget(gateInhibit, row, col++);
    
    // 换行
    row++;
    col = 0;
    
    // 顺序门
    SymbolLibraryItem *gateSequence = createSymbolItem(
        SymbolLibraryItem::SymbolType::GateSequence, tr("Sequence Gate"));
    m_gatesLayout->addWidget(gateSequence, row, col++);
    
    // 添加到滚动布局
    m_scrollLayout->addWidget(m_gatesGroup);
}

SymbolLibraryItem* SymbolLibraryPanel::createSymbolItem(SymbolLibraryItem::SymbolType symbolType, const QString &displayName)
{
    SymbolLibraryItem *item = new SymbolLibraryItem(symbolType, displayName, this);
    m_symbolItems.append(item);
    return item;
}
