#include "TreeModel.h"

#include "Node.h"

MyTree::MyTree(std::unique_ptr<TreeModel::Node>&& node, QObject * parent)
    :QAbstractItemModel(parent), parent_(std::move(node))
{

}

MyTree::~MyTree() = default;

QModelIndex MyTree::index(int row, int column, const QModelIndex& parent) const
{
    if (!hasIndex(row, column, parent))
        return  QModelIndex();

    auto parentItem = parent.isValid() ? static_cast<const TreeModel::Node*>(parent.internalPointer()) : parent_.get();

    if (auto child = parentItem->getChild(row); child != nullptr)
    {
        return createIndex(row, column, child);
    }
    return {};
}

QModelIndex MyTree::parent(const QModelIndex& child) const
{
    if (!child.isValid())
        return {};

    auto item = static_cast<const TreeModel::Node*>(child.internalPointer());
    if (item->getParent() == parent_.get())
        return QModelIndex();
    return createIndex(item->row(), 0, item->getParent());

}

int MyTree::rowCount(const QModelIndex& parent) const
{
    if (parent.column() > 0)
        return 0;

    auto item = parent.isValid() ? static_cast<const TreeModel::Node*>(parent.internalPointer()) : parent_.get();
    return item->childCount();
}

int MyTree::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 1;
}

QVariant MyTree::data(const QModelIndex& index, int role) const
{
    if (!index.isValid())
        return {};

    switch (role)
    {
    case 0:
    {
        auto item = static_cast<const TreeModel::Node*>(index.internalPointer());
        return item->data();
    }
    default:
        return {};
    }

    return{};
}

bool MyTree::insertRows(int row, int count, const QModelIndex& parent)
{
    auto currentItem = parent.isValid() ? static_cast<TreeModel::Node*>(parent.internalPointer()) : parent_.get();
    beginInsertRows(parent, row, row + count - 1);
    currentItem->appendChild(row, std::make_unique<TreeModel::Node>(currentItem,""));
    endInsertRows();
    return true;
}
