FetchContent_Declare(
    argparse
    GIT_REPOSITORY https://github.com/p-ranav/argparse
    GIT_TAG v3.2
    GIT_SHALLOW TRUE
)

FetchContent_GetProperties(argparse)
if (NOT argparse_POPULATED)
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(argparse)
endif()
