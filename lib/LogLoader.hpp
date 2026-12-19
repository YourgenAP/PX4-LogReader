#pragma once

#include <QObject>
#include <memory>

namespace ulog_cpp { class DataContainer; }

class LogLoader : public QObject
{
    Q_OBJECT

public:
    enum class Status {
        Opened, OpenFailed, Reading, Parsed, ParsingError, FatalError, Finished
    };
    Q_ENUM(Status);

public slots:
    void load(const QString& path);

signals:
    void progress(LogLoader::Status status);
    void finished(std::shared_ptr<ulog_cpp::DataContainer> dCont);
};