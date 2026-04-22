#include "customfilterproxymodel.h"

CustomFilterProxyModel::CustomFilterProxyModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
}

void CustomFilterProxyModel::setEnableIdFilter(bool enable)
{
    m_enableIdFilter = enable;
    invalidateFilter();
}

void CustomFilterProxyModel::setMinId(int id)
{
    m_minId = id;
    invalidateFilter();
}

void CustomFilterProxyModel::setEnableAgeFilter(bool enable)
{
    m_enableAgeFilter = enable;
    invalidateFilter();
}

void CustomFilterProxyModel::setMinAge(int age)
{
    m_minAge = age;
    invalidateFilter();
}

void CustomFilterProxyModel::setEnableDepartmentFilter(bool enable)
{
    m_enableDepartmentFilter = enable;
    invalidateFilter();
}

void CustomFilterProxyModel::setDepartmentKeyword(const QString &keyword)
{
    m_departmentKeyword = keyword;
    invalidateFilter();
}

bool CustomFilterProxyModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
{
    // id过滤
    if (m_enableIdFilter) {
        QModelIndex idIndex = sourceModel()->index(source_row, 0, source_parent);
        int id = sourceModel()->data(idIndex).toInt();
        if (id <= m_minId) {
            return false;
        }
    }

    // 年龄过滤
    if (m_enableAgeFilter) {
        QModelIndex ageIndex = sourceModel()->index(source_row, 2, source_parent);
        int age = sourceModel()->data(ageIndex).toInt();
        if (age <= m_minAge) {
            return false;
        }
    }

    // 部门过滤
    if (m_enableDepartmentFilter) {
        QModelIndex deptIndex = sourceModel()->index(source_row, 3, source_parent);
        QString dept = sourceModel()->data(deptIndex).toString();
        if (!dept.contains(m_departmentKeyword, Qt::CaseInsensitive)) {
            return false;
        }
    }

    // 保留原有的搜索框过滤功能（支持全局搜索所有列）
    return QSortFilterProxyModel::filterAcceptsRow(source_row, source_parent);
}
