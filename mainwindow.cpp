#include "mainwindow.h"
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_proxyModel(nullptr)
    , m_customProxyModel(nullptr)
{
    setupUI();
    loadConfig();

    m_customModel = new CustomModel(this);
    m_customModel->loadMockData();

    // 根据配置选择过滤方式
    if (m_filterType == BuiltInRegexFilter) {
        // 方式1：内置正则过滤
        m_proxyModel = new QSortFilterProxyModel(this);
        m_proxyModel->setSourceModel(m_customModel);
        m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);

        if (m_type1Config.enableFilter) {
            // 启用自定义过滤规则
            m_proxyModel->setFilterKeyColumn(m_type1Config.filterColumn);
            m_proxyModel->setFilterRegularExpression(m_type1Config.filterRegex);
        } else {
            // 不启用过滤规则，仅使用全局搜索
            m_proxyModel->setFilterKeyColumn(m_type1Config.enableGlobalSearch ? -1 : 0);
        }

        m_tableView->setModel(m_proxyModel);
    } else {
        // 方式2：重写filterAcceptsRow自定义过滤
        m_customProxyModel = new CustomFilterProxyModel(this);
        m_customProxyModel->setSourceModel(m_customModel);
        m_customProxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        m_customProxyModel->setFilterKeyColumn(m_type2Config.enableGlobalSearch ? -1 : 0);
        
        // 应用方式2的所有过滤配置
        m_customProxyModel->setEnableIdFilter(m_type2Config.enableIdFilter);
        m_customProxyModel->setMinId(m_type2Config.minId);
        m_customProxyModel->setEnableAgeFilter(m_type2Config.enableAgeFilter);
        m_customProxyModel->setMinAge(m_type2Config.minAge);
        m_customProxyModel->setEnableDepartmentFilter(m_type2Config.enableDepartmentFilter);
        m_customProxyModel->setDepartmentKeyword(m_type2Config.departmentKeyword);

        m_tableView->setModel(m_customProxyModel);
    }

    m_tableView->setSortingEnabled(true);
    m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::loadConfig()
{
    QSettings settings("config.ini", QSettings::IniFormat);
    
    // 读取公共配置
    settings.beginGroup("CommonConfig");
    int filterType = settings.value("FilterType", 2).toInt();
    m_filterType = static_cast<FilterType>(filterType);
    settings.endGroup();

    // 读取方式1配置
    settings.beginGroup("FilterType1");
    m_type1Config.enableFilter = settings.value("EnableFilter", true).toBool();
    m_type1Config.filterColumn = settings.value("FilterColumn", 0).toInt();
    m_type1Config.filterRegex = settings.value("FilterRegex", "^[6-9]$|^[1-9]\\d+$").toString();
    m_type1Config.enableGlobalSearch = settings.value("EnableGlobalSearch", false).toBool();
    settings.endGroup();

    // 读取方式2配置
    settings.beginGroup("FilterType2");
    m_type2Config.enableIdFilter = settings.value("EnableIdFilter", true).toBool();
    m_type2Config.minId = settings.value("MinId", 5).toInt();
    m_type2Config.enableAgeFilter = settings.value("EnableAgeFilter", false).toBool();
    m_type2Config.minAge = settings.value("MinAge", 30).toInt();
    m_type2Config.enableDepartmentFilter = settings.value("EnableDepartmentFilter", false).toBool();
    m_type2Config.departmentKeyword = settings.value("DepartmentKeyword", "研发").toString().remove("\"");
    m_type2Config.enableGlobalSearch = settings.value("EnableGlobalSearch", true).toBool();
    settings.endGroup();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    setWindowTitle("Qt Model View Demo");
    setMinimumSize(800, 600);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    layout->setSpacing(10);
    layout->setContentsMargins(10, 10, 10, 10);

    QHBoxLayout *filterLayout = new QHBoxLayout();
    QLabel *filterLabel = new QLabel("搜索过滤:", this);
    m_filterEdit = new QLineEdit(this);
    m_filterEdit->setPlaceholderText("输入关键词搜索所有列...");

    filterLayout->addWidget(filterLabel);
    filterLayout->addWidget(m_filterEdit);
    layout->addLayout(filterLayout);

    m_tableView = new QTableView(this);
    layout->addWidget(m_tableView);

    connect(m_filterEdit, &QLineEdit::textChanged, this, &MainWindow::onFilterTextChanged);
}

void MainWindow::onFilterTextChanged(const QString &text)
{
    if (m_filterType == BuiltInRegexFilter && m_proxyModel) {
        m_proxyModel->setFilterRegularExpression(text);
    } else if (m_filterType == CustomOverrideFilter && m_customProxyModel) {
        m_customProxyModel->setFilterRegularExpression(text);
    }
}
