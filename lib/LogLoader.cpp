#include "LogLoader.hpp"
#include <array>
#include <cstdint>
#include <QFile>
#include <ulog_cpp/data_container.hpp>
#include <ulog_cpp/reader.hpp>

void LogLoader::load(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) { emit progress(Status::OpenFailed); return; }
    emit progress(Status::Opened);

    std::array<std::uint8_t, 4096> buffer;
    const auto data_container =
        std::make_shared<ulog_cpp::DataContainer>(ulog_cpp::DataContainer::StorageConfig::FullLog);
    ulog_cpp::Reader reader{data_container};
    emit progress(Status::Reading);
    qint64 n;
    while ((n = file.read(reinterpret_cast<char*>(buffer.data()), buffer.size())) > 0)
        reader.readChunk(buffer.data(), static_cast<int>(n));
    emit progress(Status::Parsed);
    file.close();

    if (!data_container->parsingErrors().empty()) {
        emit progress(Status::ParsingError);
    }
    if (data_container->hadFatalError()) {
        emit progress(Status::FatalError);
        return;
    }

    emit progress(Status::Finished);
    emit finished(data_container);
}