cmake_minimum_required(VERSION 3.16)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(plasmoid-markdown-viewer)

set(QT_MIN_VERSION "6.7.0")
set(KF6_MIN_VERSION "6.0.0")

find_package(ECM ${KF6_MIN_VERSION} REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${ECM_MODULE_PATH})

include(ECMQmlModule)
include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

find_package(Qt6 ${QT_MIN_VERSION} REQUIRED COMPONENTS
    Core
    Qml
    Quick
)
find_package(KF6 ${KF6_MIN_VERSION} REQUIRED COMPONENTS
    Config
    KirigamiPlatform
)
find_package(Plasma REQUIRED)

include_directories(plugin)
set(markdownviewerplugin_SRCS
    plugin/markdownrenderer.cpp
)
add_library(markdownviewer)
ecm_add_qml_module(markdownviewer
    URI "xyz.barnea.markdownviewer.private"
    VERSION 1.0
    GENERATE_PLUGIN_SOURCE
)
target_sources(markdownviewer PRIVATE ${markdownviewerplugin_SRCS})
target_link_libraries(markdownviewer PRIVATE
    Plasma::Plasma
    KF6::KirigamiPlatform
    Qt::Core
    Qt::Qml
    Qt::Quick
)
ecm_finalize_qml_module(markdownviewer DESTINATION ${KDE_INSTALL_QMLDIR})

install(TARGETS markdownviewer ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
plasma_install_package(package xyz.barnea.markdownviewer)
