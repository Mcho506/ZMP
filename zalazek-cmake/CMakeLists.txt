cmake_minimum_required(VERSION 3.11...4.2.3)


set(PROJ_NAME "cmds_interpreter")
project(${PROJ_NAME})

add_subdirectory(plugin)

find_package(XercesC  REQUIRED)

include_directories(
    ${PROJECT_SOURCE_DIR}/inc
    ${XercesC_INCLUDE_DIRS}
)
add_executable(${PROJECT_NAME}
        src/main.cpp
        src/Set4LibInterface.cpp
        src/LibInterface.cpp
        src/Scene.cpp
        src/ProgramInterpreter.cpp
        src/GeomObject.cpp
        src/ComChannel.cpp
        src/xmlinterp.cpp
)
target_link_libraries(${PROJECT_NAME} xerces-c)
set_target_properties(cmds_interpreter PROPERTIES ENABLE_EXPORTS ON)
set(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -Wl,-rpath=./plugin")
add_custom_command(TARGET ${PROJ_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo " Utworzony zostal program:  ${PROJ_NAME}"
    COMMAND ${CMAKE_COMMAND} -E echo ""
  )


