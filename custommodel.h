#ifndef CUSTOMMODEL_H
#define CUSTOMMODEL_H

#include <QAbstractTableModel>
#include <QList>
#include <QVariant>

struct UserData {
    int id;
    QString name;
    int age;
    QString department;
    double salary;
};

class CustomModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit CustomModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void addData(const UserData &data);
    void loadMockData();

private:
    QList<UserData> m_data;
    QStringList m_headers;
};

#endif // CUSTOMMODEL_H
