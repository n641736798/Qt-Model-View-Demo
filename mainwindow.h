#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QSortFilterProxyModel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QSettings>
#include "custommodel.h"
#include "customfilterproxymodel.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onFilterTextChanged(const QString &text);

private:
    enum FilterType {
        BuiltInRegexFilter = 1, // 内置正则过滤（方式1）
        CustomOverrideFilter = 2 // 重写filterAcceptsRow过滤（方式2）
    };

    // 方式1：内置正则过滤配置
    struct FilterType1Config {
        bool enableFilter;
        int filterColumn;
        QString filterRegex;
        bool enableGlobalSearch;
    };

    // 方式2：自定义重写过滤配置
    struct FilterType2Config {
        bool enableIdFilter;
        int minId;
        bool enableAgeFilter;
        int minAge;
        bool enableDepartmentFilter;
        QString departmentKeyword;
        bool enableGlobalSearch;
    };

    void setupUI();
    void loadConfig();

    CustomModel *m_customModel;
    QSortFilterProxyModel *m_proxyModel;
    CustomFilterProxyModel *m_customProxyModel;
    QTableView *m_tableView;
    QLineEdit *m_filterEdit;

    // 配置参数
    FilterType m_filterType;
    FilterType1Config m_type1Config;
    FilterType2Config m_type2Config;
};

#endif // MAINWINDOW_H
