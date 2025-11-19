if(TARGET igl::core)
    return()
endif()

include(FetchContent)
FetchContent_Declare(
        libigl
        GIT_REPOSITORY https://github.com/marston2yu/libigl.git
        GIT_TAG e93686251006bc738764c64da3d1a0fd6ff54257
)
FetchContent_MakeAvailable(libigl)

#get_target_property(LIBIGL_IID CoMISo INTERFACE_INCLUDE_DIRECTORIES)
#set_target_properties(CoMISo PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${LIBIGL_IID}")
get_target_property(LIBIGL_IID glad INTERFACE_INCLUDE_DIRECTORIES)
set_target_properties(glad PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${LIBIGL_IID}")
get_target_property(LIBIGL_IID glfw INTERFACE_INCLUDE_DIRECTORIES)
set_target_properties(glfw PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${LIBIGL_IID}")
