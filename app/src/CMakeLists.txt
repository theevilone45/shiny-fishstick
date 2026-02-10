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

add_binary(${PROJECT_NAME} ${SRC_FILES} ${CMAKE_CURRENT_LIST_DIR}/../include ${EXTERNAL_LIBS})

