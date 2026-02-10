function(add_binary BINARY BINARY_SOURCES BINARY_INCLUDES BINARY_DEPENDENCIES)
    add_executable(${BINARY} ${BINARY_SOURCES})
    target_include_directories(${BINARY} PUBLIC ${BINARY_INCLUDES})
    target_link_libraries(${BINARY} PRIVATE ${BINARY_DEPENDENCIES})
    set_target_properties(${BINARY} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        POSITION_INDEPENDENT_CODE ON
    )
    install(TARGETS ${BINARY} DESTINATION bin)
    message(STATUS "Executable ${BINARY} added with sources: ${BINARY_SOURCES}")
endfunction()