#pragma once

#include <QObject>
#include <QThread>
#include <QUrl>
#include <qqmlintegration.h>
#include <cstdint>
#include <memory>
#include "LogLoader.hpp"
#include "DataCache.hpp"
#include "TopicTreeModel.hpp"
#include "PlotListModel.hpp"
#include "ulog_cpp/data_container.hpp"

class App : public QObject {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(uint8_t progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(TopicTreeModel* topicModel READ topicModel CONSTANT)
    Q_PROPERTY(PlotListModel* plotModel READ plotModel CONSTANT)

public:
    Q_INVOKABLE void openFile(const QUrl& path);
    Q_INVOKABLE void selectField(const QModelIndex& index);
    uint8_t progress() const;
    TopicTreeModel* topicModel();
    PlotListModel* plotModel();

    explicit App(QObject* parent = nullptr);
    ~App() override;

private slots:
    void onProgress(LogLoader::Status status);
    void onLoaded(std::shared_ptr<ulog_cpp::DataContainer> dCont);

signals:
    void progressChanged(const uint8_t newProgress);
    void startLoad(const QString& path);
    void logLoaded();
    void logFailed();

private:
    //std::shared_ptr<ulog_cpp::DataContainer> dataContainer;
    DataCache dataCache;
    QThread worker;
    TopicTreeModel m_topicModel;
    PlotListModel m_plotModel;
    LogLoader logLoader;
    uint8_t m_progress = 0;
};
