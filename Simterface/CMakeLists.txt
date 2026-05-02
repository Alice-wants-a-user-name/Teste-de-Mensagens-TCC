cmake_minimum_required(VERSION 3.16)
project(Simterface VERSION 0.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 REQUIRED COMPONENTS Quick)
qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appSimterface
    main.cpp
)

qt_add_qml_module(appSimterface
    URI Simterface
    VERSION 1.0

    QML_FILES
        Main.qml
    SOURCES
        includes.h
        utils.h
        simterface.h
        udpMessage.h
        udpSocket.h
        Simterface.cpp
        UdpMessage.cpp
        UdpSocket.cpp
        Utils.cpp
        udpSocketSend.h
        UdpSocketSend.cpp

    RESOURCES
        resources.qrc
            Images/Certidao.png
            SOURCES Properties.h
)

set_target_properties(appSimterface PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appSimterface
    PRIVATE Qt6::Quick
)

include(GNUInstallDirs)
install(TARGETS appSimterface
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
