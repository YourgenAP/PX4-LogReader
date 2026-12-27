#include "DataCache.hpp"
#include <utility>
#include <ulog_cpp/data_container.hpp>

const LogField* DataCache::get(const FieldKey& key) const {
    auto it = logFields.find(key);
    if (it == logFields.end()) return nullptr;
    return &it->second;
}

bool DataCache::add(const FieldKey& key, std::vector<std::uint64_t> time, std::vector<double> value) {
    if (time.size() != value.size()) return false;
    const auto pair = logFields.try_emplace(key, LogField{std::move(value), std::move(time)});
    return pair.second;
}

void DataCache::setDataContainer(std::shared_ptr<ulog_cpp::DataContainer> dCont) {
    logFields.clear();

    dataContainer = std::move(dCont);
}