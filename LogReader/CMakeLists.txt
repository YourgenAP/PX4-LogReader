qt_add_executable(PX4-LogReader
    src/App.cpp
    src/App.hpp
    src/main.cpp
)

qt_add_qml_module(PX4-LogReader
    URI LogReader
    QML_FILES
        qml/MainWindow.qml
        qml/PlotPanel.qml
)

target_link_libraries(PX4-LogReader PRIVATE Qt6::Quick Qt6::Graphs logcore)
target_include_directories(PX4-LogReader PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
set_target_properties(PX4-LogReader PROPERTIES WIN32_EXECUTABLE TRUE)