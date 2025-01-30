cmake_minimum_required (VERSION 3.28)

project("WindowEngine")


add_subdirectory("ImGui")
add_subdirectory("SimpleLogger")

set(WINDOWENGINE_SOURCE_IN
    "${CMAKE_CURRENT_LIST_DIR}/WindowEngine/Window/Window.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/WindowEngine/InputServer/InputServer.cpp"
    )

set(WINDOWENGINE_HEADER_IN
    "${CMAKE_CURRENT_LIST_DIR}/WindowEngine/Window/Window.hpp"
    "${CMAKE_CURRENT_LIST_DIR}/WindowEngine/InputServer/InputServer.hpp"
    )

list(APPEND WINDOWENGINE_SOURCE_IN ${IM_GUI_SOURCE})
list(APPEND WINDOWENGINE_HEADER_IN ${IM_GUI_HEADER})


list(APPEND WINDOWENGINE_SOURCE_IN ${SLOGGER_SOURCE})
list(APPEND WINDOWENGINE_HEADER_IN ${SLOGGER_HEADER})

set(WINDOWENGINE_SOURCE ${WINDOWENGINE_SOURCE_IN} PARENT_SCOPE)
set(WINDOWENGINE_HEADER ${WINDOWENGINE_HEADER_IN} PARENT_SCOPE)