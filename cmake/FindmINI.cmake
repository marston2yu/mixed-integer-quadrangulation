if (TARGET mINI)
    return()
endif ()

include(FetchContent)
FetchContent_Declare(
        mini
        GIT_REPOSITORY https://github.com/pulzed/mINI.git
        GIT_TAG 0.9.14
)
FetchContent_MakeAvailable(mini)

add_library(mINI INTERFACE)
target_include_directories(mINI INTERFACE ${mini_SOURCE_DIR}/src)