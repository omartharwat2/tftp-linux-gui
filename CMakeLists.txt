cmake_minimum_required(VERSION 3.22)
project(tftp_gui VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "src/*.h")

include(GNUInstallDirs)

add_executable(tftp_gui ${SOURCES} ${HEADERS} res/resources.qrc)

target_link_libraries(tftp_gui PRIVATE Qt6::Widgets)

# Installation Rules
install(TARGETS tftp_gui
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES res/icon.png
    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps
    RENAME tftp_gui.png
)

install(FILES res/tftp_gui.desktop
    DESTINATION ${CMAKE_INSTALL_DATADIR}/applications
)

# CPack Configuration
set(CPACK_PACKAGE_NAME "tftp-gui")
set(CPACK_PACKAGE_VENDOR "Vartoulo")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Modern TFTP Client and Server Manager")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Omar Tharwat")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "tftp-hpa, tftpd-hpa, libc6, libstdc++6")
set(CPACK_DEBIAN_PACKAGE_SECTION "network")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_GENERATOR "DEB;TGZ")

include(CPack)
