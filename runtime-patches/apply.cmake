# Patches lib/rt64, plume (rt64's own submodule) and lib/N64ModernRuntime with this project's changes: runtime-patches/<project>-<n>-*.patch, in
# order of name, numbers as numbers (README.md here). Doing it again changes nothing: the patches are taken out first and
# put back.
#
#   include(runtime-patches/apply.cmake)   and eltale_apply_patches() (CMakeLists.txt, before rt64 is added)
#   cmake -P runtime-patches/apply.cmake   from the repo's root

set(ELTALE_ROOT "${CMAKE_CURRENT_LIST_DIR}/..")

# The folder a patch's project is in: plume is rt64's own submodule.
function(eltale_project_dir root project out)
    if (project STREQUAL "plume")
        set(${out} "${root}/lib/rt64/src/contrib/plume" PARENT_SCOPE)
    else()
        set(${out} "${root}/lib/${project}" PARENT_SCOPE)
    endif()
endfunction()

function(eltale_apply_patches)
    get_filename_component(root "${ELTALE_ROOT}" ABSOLUTE)
    file(GLOB patches "${root}/runtime-patches/*.patch")
    list(SORT patches COMPARE NATURAL)

    set(reversed ${patches})
    list(REVERSE reversed)
    foreach (patch IN LISTS reversed)
        get_filename_component(name "${patch}" NAME)
        string(REGEX REPLACE "-[0-9]+-.*" "" project "${name}")
        eltale_project_dir("${root}" "${project}" project_dir)
        execute_process(COMMAND git apply --whitespace=nowarn --reverse "${patch}"
            WORKING_DIRECTORY "${project_dir}" RESULT_VARIABLE result OUTPUT_QUIET ERROR_QUIET)
    endforeach()

    foreach (patch IN LISTS patches)
        get_filename_component(name "${patch}" NAME)
        string(REGEX REPLACE "-[0-9]+-.*" "" project "${name}")
        eltale_project_dir("${root}" "${project}" project_dir)
        execute_process(COMMAND git apply --whitespace=nowarn "${patch}"
            WORKING_DIRECTORY "${project_dir}" RESULT_VARIABLE result ERROR_VARIABLE error)
        if (NOT result EQUAL 0)
            message(FATAL_ERROR "${name} doesn't apply to ${project_dir}:\n${error}")
        endif()
    endforeach()
endfunction()

if (CMAKE_SCRIPT_MODE_FILE STREQUAL CMAKE_CURRENT_LIST_FILE)
    eltale_apply_patches()
endif()
