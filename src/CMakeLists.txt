add_library(uap-qt SHARED
    QUaParser.cpp
    QUaParser
    quaparser.h
)

target_link_libraries(uap-qt PUBLIC
    Qt6::Core
    uap-cpp::uap-cpp-shared
)

target_include_directories(uap-qt
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/uap-qt>
)


install(
    FILES 
        QUaParser
        quaparser.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/uap-qt
)
