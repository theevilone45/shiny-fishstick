#[[.rst:
add_plugin
----------

Add a shared library plugin with standard dependencies.

.. code-block:: cmake

    add_plugin(<name>
        SOURCES <src...>
        INCLUDES <include...>
        DEPS <libs...>
    )
]]
function(add_plugin PLUGIN_NAME)
    cmake_parse_arguments(AP "" "" "SOURCES;INCLUDES;DEPS" ${ARGN})
    if(NOT AP_SOURCES)
        message(FATAL_ERROR "add_plugin(${PLUGIN_NAME}) requires SOURCES")
    endif()
    add_library(${PLUGIN_NAME} SHARED ${AP_SOURCES})
    target_include_directories(${PLUGIN_NAME} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../../include
        ${AP_INCLUDES}
    )
    target_link_libraries(${PLUGIN_NAME} PRIVATE
        raylib
        spdlog::spdlog
        nlohmann_json::nlohmann_json
        ${AP_DEPS}
    )
    set_target_properties(${PLUGIN_NAME} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        POSITION_INDEPENDENT_CODE ON
    )
    install(TARGETS ${PLUGIN_NAME} DESTINATION plugins)
    message(STATUS "Plugin ${PLUGIN_NAME} added with sources: ${AP_SOURCES}")
endfunction()