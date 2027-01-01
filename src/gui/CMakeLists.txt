cmake_minimum_required(VERSION 3.16)
find_package(Qt6 QUIET COMPONENTS Widgets)
if(TARGET Qt6::Widgets)
    add_executable(meetup_gui WIN32
        main_gui.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
    )
    set_target_properties(meetup_gui PROPERTIES
        AUTOMOC ON
        AUTOUIC ON
    )
    target_link_libraries(meetup_gui PRIVATE
        meetup_core
        Qt6::Widgets
    )
endif()