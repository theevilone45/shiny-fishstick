function(add_plugin PLUGIN_NAME PLUGIN_SOURCES)
    add_library(${PLUGIN_NAME} SHARED ${PLUGIN_SOURCES})
    target_include_directories(${PLUGIN_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
    target_link_libraries(${PLUGIN_NAME} PRIVATE raylib spdlog::spdlog nlohmann_json::nlohmann_json)
    set_target_properties(${PLUGIN_NAME} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        POSITION_INDEPENDENT_CODE ON
    )
    install(TARGETS ${PLUGIN_NAME} DESTINATION plugins)
    message(STATUS "Plugin ${PLUGIN_NAME} added with sources: ${PLUGIN_SOURCES}")
endfunction()