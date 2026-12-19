qt_add_executable(PX4-LogReader
    src/App.cpp
    src/App.hpp
    src/main.cpp
)

qt_add_qml_module(PX4-LogReader
    URI LogReader
    QML_FILES
        qml/MainWindow.qml
)

target_link_libraries(PX4-LogReader PRIVATE Qt6::Quick logcore)

set_target_properties(PX4-LogReader PROPERTIES WIN32_EXECUTABLE TRUE)