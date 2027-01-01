#pragma once

#include "FieldKey.hpp"
#include <vector>
#include <QAbstractListModel>


class PlotListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles { TitleRole = Qt::UserRole + 1 };

    explicit PlotListModel(QObject* parent = nullptr);

    static constexpr int maxPlots = 5;

    int rowCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addPlot(const FieldKey& fieldKey);
    void clearModel();

private:
    std::vector<FieldKey> fields;
};