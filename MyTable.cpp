#include "MyTable.h"

namespace
{
    enum class ColumnType
    {
        Name,
        Value,

        Count
    };
}

MyTable::MyTable(QObject * parent)
    :QAbstractTableModel(parent)
{}

int MyTable::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return data_.size();
}

int MyTable::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return static_cast<int>(ColumnType::Count);
}

QVariant MyTable::data(const QModelIndex &index, int role) const
{
    if(index.isValid())
        return{};

    auto rowIndex = index.row();
    auto columnIndex = index.column();

    if(rowIndex >= static_cast<int>(data_.size()) && columnIndex >=  static_cast<int>(data_[rowIndex].size()))
        return {};

    switch(role)
    {
    case 0:
    {
        return data_[rowIndex][columnIndex];
    }
    default:
        return {};
    }
}
