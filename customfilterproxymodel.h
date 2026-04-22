#ifndef CUSTOMFILTERPROXYMODEL_H
#define CUSTOMFILTERPROXYMODEL_H

#include <QSortFilterProxyModel>

class CustomFilterProxyModel : public QSortFilterProxyModel
{
    Q_OBJECT
public:
    explicit CustomFilterProxyModel(QObject *parent = nullptr);
    void setEnableIdFilter(bool enable);
    void setMinId(int id);
    void setEnableAgeFilter(bool enable);
    void setMinAge(int age);
    void setEnableDepartmentFilter(bool enable);
    void setDepartmentKeyword(const QString &keyword);

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    // id过滤
    bool m_enableIdFilter = true;
    int m_minId = 5;
    // 年龄过滤
    bool m_enableAgeFilter = false;
    int m_minAge = 30;
    // 部门过滤
    bool m_enableDepartmentFilter = false;
    QString m_departmentKeyword = "研发";
};

#endif // CUSTOMFILTERPROXYMODEL_H
