#pragma once

#include <QAbstractItemModel>

#include <memory>
#include "Node.h"
class MyTree : public QAbstractItemModel
{
public:

    MyTree(std::unique_ptr<TreeModel::Node>&& node, QObject* parent = nullptr);

    ~MyTree();

    QModelIndex index(int row, int column, const QModelIndex& parent) const override;

    QModelIndex parent(const QModelIndex& child) const override;

    int rowCount(const QModelIndex& parent) const override;

    int columnCount(const QModelIndex& parent) const override;

    QVariant data(const QModelIndex& index, int role) const override;

    bool insertRows(int row, int count, const QModelIndex& parent = QModelIndex()) override;

private:
    std::unique_ptr<TreeModel::Node> parent_;

};
