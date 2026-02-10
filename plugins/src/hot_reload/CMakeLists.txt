set(EXTERNAL_LIBS spdlog::spdlog)
set(INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
set(SRCS HotReload.cpp)

add_static_lib(HotReload ${SRCS} ${INCLUDE_DIRS} ${EXTERNAL_LIBS})