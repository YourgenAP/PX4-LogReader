#pragma once

#include <map>
#include <memory>
#include <vector>
#include <cstdint>
#include "FieldKey.hpp"
#include "LogField.hpp"

namespace ulog_cpp { class DataContainer; }

class DataCache {
public:
    const LogField* get(const FieldKey& key) const;
    bool add(const FieldKey& key, std::vector<std::uint64_t> time, std::vector<double> value);
    void setDataContainer(std::shared_ptr<ulog_cpp::DataContainer> dCont);

private:
    std::map<FieldKey, LogField> logFields;
    std::shared_ptr<ulog_cpp::DataContainer> dataContainer;
};
