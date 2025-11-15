# Copyright (C) 2022 The Qt Company Ltd.
# SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

cmake_minimum_required(VERSION 3.16)
project(openglwindow LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)


set(QT6_DIR "D:/Qt/6.10.0/msvc2022_64")
set(CMAKE_PREFIX_PATH ${QT6_DIR})

find_package(Qt6 REQUIRED COMPONENTS Core Gui OpenGL)

qt_standard_project_setup()


set(AppList
    main_qt
    main_2vaos
    main_texture
)

file(GLOB AllFile "ImpSrc/*.cpp")
source_group("AllFile" FILES ${AllFile})

foreach(App ${AppList})
    # create_project_from_sources(${CHAPTER} ${DEMO})
    qt_add_executable(${App}
      ${App}.cpp
       openglwindow.cpp openglwindow.h
       openGL.qrc
    )

    set_target_properties(${App} PROPERTIES
        WIN32_EXECUTABLE TRUE
        MACOSX_BUNDLE TRUE
    )

    target_link_libraries(${App} PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::OpenGL
    )

    install(TARGETS ${App}
        BUNDLE  DESTINATION .
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    )
endforeach(DEMO)



# install(TARGETS openglwindow
#     BUNDLE  DESTINATION .
#     RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
#     LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
# )

# qt_generate_deploy_app_script(
#     TARGET openglwindow
#     OUTPUT_SCRIPT deploy_script
#     NO_UNSUPPORTED_PLATFORM_ERROR
# )
# install(SCRIPT ${deploy_script})
