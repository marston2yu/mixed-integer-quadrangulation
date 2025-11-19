if (TARGET Directional)
    return()
endif ()

include(FetchContent)
FetchContent_Declare(
        Directional
        GIT_REPOSITORY https://github.com/marston2yu/Directional
        GIT_TAG 69021d53ce7fe560efd4fa720ff2d192b4aa1604
)
FetchContent_MakeAvailable(Directional)

#file(GLOB Directional_SRC ${directional_SOURCE_DIR}/include/directional/*.cpp ${directional_SOURCE_DIR}/include/directional/*.h
#        ${directional_SOURCE_DIR}/include/directional/*.hpp)
add_library(Directional INTERFACE)
#get_target_property(IGL_INCLDUE igl::core INCLUDE_DIRECTORIES)
target_include_directories(Directional INTERFACE ${directional_SOURCE_DIR}/include)
#target_link_libraries(Directional Eigen3::Eigen igl::core)