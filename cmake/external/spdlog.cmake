FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)

FetchContent_GetProperties(spdlog)
if (NOT spdlog_POPULATED)
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(spdlog)
endif()
