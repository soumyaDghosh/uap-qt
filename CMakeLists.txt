cmake_minimum_required(VERSION 3.30)

project(uap-qt)

set(QT_MIN_VERSION "6.7.0")
set(PROJECT_VERSION "1.0.0")
set(CMAKE_AUTOMOC ON)

find_package(uap-cpp CONFIG REQUIRED)

find_package(Qt6 ${QT_MIN_VERSION} CONFIG REQUIRED Core)

add_subdirectory(src)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(
    TARGETS         uap-qt
    EXPORT          uap-qtTargets
    ARCHIVE         DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY         DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME         DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT uap-qtTargets
        FILE   uap-qtTargets.cmake
        NAMESPACE uap-qt::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uap-qt
)

configure_package_config_file(
        ${CMAKE_CURRENT_LIST_DIR}/uap-qtConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/uap-qtConfig.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uap-qt
)

write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/uap-qtConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
)

install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/uap-qtConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/uap-qtConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uap-qt
)
