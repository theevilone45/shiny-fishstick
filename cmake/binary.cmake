#[[.rst:
add_binary
----------

Add an executable target with include directories and dependencies.

.. code-block:: cmake

    add_binary(<name>
        SOURCES <src...>
        INCLUDES <include...>
        DEPS <libs...>
    )
]]
function(add_binary BINARY)
    cmake_parse_arguments(AB "" "" "SOURCES;INCLUDES;DEPS" ${ARGN})
    if(NOT AB_SOURCES)
        message(FATAL_ERROR "add_binary(${BINARY}) requires SOURCES")
    endif()
    add_executable(${BINARY} ${AB_SOURCES})
    if(AB_INCLUDES)
        target_include_directories(${BINARY} PUBLIC ${AB_INCLUDES})
    endif()
    if(AB_DEPS)
        target_link_libraries(${BINARY} PRIVATE ${AB_DEPS})
    endif()
    set_target_properties(${BINARY} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        POSITION_INDEPENDENT_CODE ON
    )
    install(TARGETS ${BINARY} DESTINATION bin)
    message(STATUS "Executable ${BINARY} added with sources: ${AB_SOURCES}")
endfunction()