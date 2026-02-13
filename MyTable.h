#ifndef MYTABLE_H
#define MYTABLE_H

#include <QAbstractTableModel>
#include <QString>
#include <vector>


class MyTable: public QAbstractTableModel
{

public:

    MyTable(QObject * parent = nullptr);

    int rowCount(const QModelIndex &parent) const final;
    int columnCount(const QModelIndex &parent) const final;
    QVariant data(const QModelIndex &index, int role) const final;
private:
    std::vector<std::vector<QString>> data_;
};

#endif // MYTABLE_H
