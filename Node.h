#pragma once

#include <vector>
#include <memory>

#include <QString>

namespace TreeModel
{
class Node
{
public:
    Node(Node* parent, const QString& data);

    int row() const;
    int childCount() const;

    void setData(const QString& data);
    QString data() const;
    Node* getParent() const;
    Node* notConst();
    Node* getChild(int row) const;

    void appendChild(int row, std::unique_ptr<Node>&& child);
    std::vector<std::unique_ptr<Node>> child_;
private:

    Node* parent_;

    QString data_;
};
}
