#pragma once

#include "FieldKey.hpp"
#include <memory>
#include <vector>
#include <optional>
#include <QAbstractItemModel>

namespace ulog_cpp { class DataContainer; }

class TopicTreeModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    enum Roles { IsLeafRole = Qt::UserRole + 1 };

    explicit TopicTreeModel(QObject* parent = nullptr);

    void setDataContainer(const std::shared_ptr<ulog_cpp::DataContainer>& container);

    const FieldKey* fieldKey(const QModelIndex& index) const;

    QModelIndex index(int row, int column, const QModelIndex& parent = {}) const override;
    QModelIndex parent(const QModelIndex& index) const override;
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

private:
    struct Node {
        QString name;
        Node* parent = nullptr;
        int row = 0;
        std::vector<std::unique_ptr<Node>> children;
        std::optional<FieldKey> key;
    };

    Node* nodeFromIndex(const QModelIndex& index) const;

    std::unique_ptr<Node> root;
};