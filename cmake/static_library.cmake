function(add_static_lib STATIC_LIB STATIC_LIB_SOURCES STATIC_LIB_INCLUDES STATIC_LIB_DEPENDENCIES)
    add_library(${STATIC_LIB} STATIC ${STATIC_LIB_SOURCES})
    target_include_directories(${STATIC_LIB} PUBLIC ${STATIC_LIB_INCLUDES})
    target_link_libraries(${STATIC_LIB} PRIVATE ${STATIC_LIB_DEPENDENCIES})
    set_target_properties(${STATIC_LIB} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        POSITION_INDEPENDENT_CODE ON
    )
    message(STATUS "Static Lib ${STATIC_LIB} added with sources: ${STATIC_LIB_SOURCES}")
endfunction()