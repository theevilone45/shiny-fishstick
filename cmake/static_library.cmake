#[[.rst:
add_static_lib
--------------

Add a static library target with include directories and dependencies.

.. code-block:: cmake

    add_static_lib(<name>
        SOURCES <src...>
        INCLUDES <include...>
        DEPS <libs...>
    )
]]
function(add_static_lib STATIC_LIB)
    cmake_parse_arguments(ASL "" "" "SOURCES;INCLUDES;DEPS" ${ARGN})
    if(NOT ASL_SOURCES)
        message(FATAL_ERROR "add_static_lib(${STATIC_LIB}) requires SOURCES")
    endif()
    add_library(${STATIC_LIB} STATIC ${ASL_SOURCES})
    if(ASL_INCLUDES)
        target_include_directories(${STATIC_LIB} PUBLIC ${ASL_INCLUDES})
    endif()
    if(ASL_DEPS)
        target_link_libraries(${STATIC_LIB} PRIVATE ${ASL_DEPS})
    endif()
    set_target_properties(${STATIC_LIB} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        POSITION_INDEPENDENT_CODE ON
    )
    message(STATUS "Static Lib ${STATIC_LIB} added with sources: ${ASL_SOURCES}")
endfunction()