#include "PlotListModel.hpp"

PlotListModel::PlotListModel(QObject* parent) :
    QAbstractListModel(parent) {}


int PlotListModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid())
        return 0;
    return static_cast<int>(fields.size());
}

QVariant PlotListModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid())
        return {};
    int entry = index.row();
    switch (role) {
        case Qt::DisplayRole: return QString::fromStdString(fields[entry].name);
        case TitleRole:       {
            const auto& field = fields[entry];
            QString qNameString = QString::fromStdString(field.name);
            QString qIdString = QString::number(field.id);
            QString qFieldString = QString::fromStdString(field.field);
            return qNameString + "/" + qIdString + "/" + qFieldString;
        }
    }
    return {};
}

QHash<int, QByteArray> PlotListModel::roleNames() const {
    auto roles = QAbstractItemModel::roleNames();
    roles[TitleRole] = "title";
    return roles;
}

void PlotListModel::addPlot(const FieldKey& fieldKey) {
    if (fields.size() == maxPlots) return;
    for (const FieldKey& key : fields) {
        if (key == fieldKey) return;
    }
    int pos = fields.size();
    beginInsertRows({}, pos, pos);
    fields.push_back(fieldKey);
    endInsertRows();
}

void PlotListModel::clearModel() {
    beginResetModel();
    fields.clear();
    endResetModel();
}