#include "custommodel.h"

CustomModel::CustomModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    m_headers << "ID" << "姓名" << "年龄" << "部门" << "薪资";
}

int CustomModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_data.size();
}

int CustomModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_headers.size();
}

QVariant CustomModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_data.size())
        return QVariant();

    const UserData &user = m_data[index.row()];

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case 0: return user.id;
        case 1: return user.name;
        case 2: return user.age;
        case 3: return user.department;
        case 4: return QString::number(user.salary, 'f', 2);
        default: return QVariant();
        }
    } else if (role == Qt::TextAlignmentRole) {
        return Qt::AlignCenter;
    }

    return QVariant();
}

QVariant CustomModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        if (section >= 0 && section < m_headers.size())
            return m_headers[section];
    }
    return QVariant();
}

void CustomModel::addData(const UserData &data)
{
    beginInsertRows(QModelIndex(), m_data.size(), m_data.size());
    m_data.append(data);
    endInsertRows();
}

void CustomModel::loadMockData()
{
    beginResetModel();
    m_data.clear();

    addData({1, "张三", 28, "研发部", 12000.50});
    addData({2, "李四", 32, "产品部", 15000.00});
    addData({3, "王五", 25, "设计部", 10000.75});
    addData({4, "赵六", 35, "研发部", 18000.00});
    addData({5, "钱七", 29, "市场部", 9500.00});
    addData({6, "孙八", 31, "产品部", 16000.50});
    addData({7, "周九", 27, "研发部", 11500.00});
    addData({8, "吴十", 33, "人事部", 8500.00});
    addData({9, "郑十一", 26, "设计部", 10500.00});
    addData({10, "王十二", 30, "市场部", 13000.00});

    endResetModel();
}
