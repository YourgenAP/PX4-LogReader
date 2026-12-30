qt_add_library(logcore STATIC
    DataCache.cpp
    DataCache.hpp
    FieldKey.hpp
    LogField.hpp
    LogLoader.cpp
    LogLoader.hpp
    TopicTreeModel.cpp
    TopicTreeModel.hpp
    PlotListModel.hpp
    PlotListModel.cpp
)
target_link_libraries(logcore PUBLIC Qt6::Core)
target_link_libraries(logcore PUBLIC ulog_cpp::ulog_cpp)
target_include_directories(logcore INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})