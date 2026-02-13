#include "Node.h"

namespace TreeModel
{
    Node::Node(Node* parent, const QString& data)
        :parent_(parent), data_(data)
    {}

    int Node::row() const
    {
        if (parent_ == nullptr)
            return 0;

        auto it = std::find_if(parent_->child_.cbegin(), parent_->child_.cend(), [this](const std::unique_ptr<TreeModel::Node>& treeItem)
            {
                return treeItem.get() == this;
            });

        if (it != parent_->child_.cend())
        {
            return std::distance(parent_->child_.cbegin(), it);
        }

        Q_ASSERT(false); // should not happen
        return -1;
    }

    int Node::childCount() const
    {
        return child_.size();
    }

    void Node::setData(const QString & data)
    {
        data_ = data;
    }

    QString Node::data() const
    {
        return data_;
    }

    Node* Node::getParent() const
    {
        return parent_;
    }

    Node* Node::notConst()
    {
        return nullptr;
    }

    Node* Node::getChild(int row) const
    {
        if (row > child_.size())
            return nullptr;

        return child_.at(row).get();
    }

    void Node::appendChild(int row, std::unique_ptr<Node>&& child)
    {
        child->setData(QString("string %1").arg(child_.size()));
        child_.emplace_back(std::move(child));
    }

}
