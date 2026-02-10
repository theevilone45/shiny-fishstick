set (SRC_FILES
    main.cpp
)

set (EXTERNAL_LIBS
    raylib
    argparse
    nlohmann_json::nlohmann_json
    spdlog::spdlog
    HotReload
)

add_binary(${PROJECT_NAME}
    SOURCES ${SRC_FILES}
    INCLUDES ${CMAKE_CURRENT_LIST_DIR}/../include
    DEPS ${EXTERNAL_LIBS}
)

