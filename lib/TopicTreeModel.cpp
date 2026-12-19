#include "TopicTreeModel.hpp"
#include <ulog_cpp/data_container.hpp>

TopicTreeModel::TopicTreeModel(QObject* parent) :
    QAbstractItemModel(parent),
    root(std::make_unique<Node>()) {}

TopicTreeModel::Node* TopicTreeModel::nodeFromIndex(const QModelIndex& index) const
{
    if (!index.isValid())
        return root.get();
    return static_cast<Node*>(index.internalPointer());
}

void TopicTreeModel::setDataContainer(const std::shared_ptr<ulog_cpp::DataContainer>& container) {
    beginResetModel();
    root = std::make_unique<Node>();

    auto addChild = [](Node* parent, const QString& name) {
        auto child = std::make_unique<Node>();
        child->name = name;
        child->parent = parent;
        child->row = static_cast<int>(parent->children.size());
        Node* raw = child.get();
        parent->children.push_back(std::move(child));
        return raw;
    };

    Node* topicNode = nullptr;
    for (const auto& [subKey, subscription] : container->subscriptionsByNameAndMultiId()) {
        const QString topicName = QString::fromStdString(subKey.name);

        if (!topicNode || topicNode->name != topicName)
            topicNode = addChild(root.get(), topicName);

        Node* idNode = addChild(topicNode, QString::number(subKey.multi_id));

        for (const std::string& field : subscription->fieldNames()) {
            if (field == "timestamp" || field.rfind("_padding", 0) == 0)
                continue;
            Node* leaf = addChild(idNode, QString::fromStdString(field));
            leaf->key = FieldKey{subKey.name, static_cast<std::uint8_t>(subKey.multi_id), field};
        }
    }

    endResetModel();
}

const FieldKey* TopicTreeModel::fieldKey(const QModelIndex& index) const {
    Node* node = nodeFromIndex(index);
    if (node->key.has_value())
        return &*node->key;
    return nullptr;
}

QModelIndex TopicTreeModel::index(int row, int column, const QModelIndex& parent) const {
    if (!hasIndex(row, column, parent))
        return {};

    Node* parentNode = nodeFromIndex(parent);
    Node* childNode = parentNode->children[row].get();
    return createIndex(row, column, childNode);
}

QModelIndex TopicTreeModel::parent(const QModelIndex& index) const {
    if (!index.isValid())
        return {};

    Node* parentNode = nodeFromIndex(index)->parent;
    if (parentNode == root.get())
        return {};
    return createIndex(parentNode->row, 0, parentNode);
}

int TopicTreeModel::rowCount(const QModelIndex& parent) const {
    Node* node = nodeFromIndex(parent);
    return static_cast<int>(node->children.size());
}

int TopicTreeModel::columnCount(const QModelIndex&) const {
    return 1;
}

QVariant TopicTreeModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid())
        return {};
    const Node* node = nodeFromIndex(index);
    switch (role) {
        case Qt::DisplayRole: return node->name;
        case IsLeafRole:      return node->key.has_value();
    }
    return {};
}

QHash<int, QByteArray> TopicTreeModel::roleNames() const {
    auto roles = QAbstractItemModel::roleNames();
    roles[IsLeafRole] = "isLeaf";
    return roles;
}