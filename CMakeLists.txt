cmake_minimum_required(VERSION 3.28)

project(GlobleCMlist LANGUAGES CXX)

set(CMAKE_COLOR_DIAGNOSTICS ON)

# Enforce GCC compiler strictly - fail if anything else is detected
if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    message(FATAL_ERROR "This project strictly requires the GNU GCC compiler! Detected unsupported compiler: '${CMAKE_CXX_COMPILER_ID}'. Please configure using a GCC toolchain preset.")
endif()

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
    message(STATUS "CCache enabled: compilation times will be heavily reduced on rebuilds.")
endif()

# Generates compile_commands.json for LSP and debugging tools
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20) # stander C++20 use
set(CMAKE_CXX_STANDARD_REQUIRED ON) # make sure to use C++20, and fail other wise
set(CMAKE_CXX_EXTENSIONS OFF) # use c++ standerd terms and prevent compiler shortcats

# Route all compiled binaries to a clean /bin/ folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Organizing the Files Tree structure
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# Enable Link-Time Optimization (IPO/LTO) for Release builds
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported OUTPUT error)
if(ipo_supported)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
    message(STATUS "IPO/LTO enabled for Release builds")
endif()

# Enable testing framework support
enable_testing()

function(apply_all_exact_settings target_name subproject_dir sources_list headers_list)
    set_target_properties(${target_name} PROPERTIES
        CXX_STANDARD 20
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
        UNITY_BUILD ON
    )

    if(ipo_supported)
        set_property(TARGET ${target_name} PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
    endif()

    # Include directories (Internal src + Public include)
    target_include_directories(${target_name}
        PRIVATE
            ${subproject_dir}/src
        PUBLIC
            ${subproject_dir}/include
    )

    source_group(TREE "${subproject_dir}/src" PREFIX "Source Files" FILES ${sources_list})
    source_group(TREE "${subproject_dir}/include" PREFIX "Header Files" FILES ${headers_list})

    # compiler to compile heavy headers one time in bolb if not changed - ${PROJECT_NAME} can be better sometimes
    target_precompile_headers(${target_name} PRIVATE
        <vector>
        <string>
        <memory>
    )

    # SIMD optimizations
    target_compile_options(${target_name} PRIVATE -mavx2)

    # Strict warnings and error handling
    target_compile_options(${target_name} PRIVATE
        -Wall
        -Wextra
        -Werror
        -Wpedantic
        -Wshadow
        -Wnon-virtual-dtor
    )

    # Debug information and zero-optimization for debug inspection
    target_compile_options(${target_name} PRIVATE $<$<CONFIG:Debug>:-g -O0>)

    # AddressSanitizer only works on Unix-like systems (Linux, WSL, macOS), not native MinGW-w64 GCC
    if(NOT WIN32)
        target_compile_options(${target_name} PRIVATE $<$<CONFIG:Debug>:-fsanitize=address>)
        target_link_options(${target_name} PRIVATE $<$<CONFIG:Debug>:-fsanitize=address>)
    endif()

    # Separate functions and data into individual sections so unused ones can be stripped
    target_compile_options(${target_name} PRIVATE -ffunction-sections -fdata-sections)
    # Garbage collect unused sections during linking (Release builds)
    target_link_options(${target_name} PRIVATE $<$<CONFIG:Release>:-Wl,--gc-sections>)

    # Hide symbols by default to speed up linking and execution
    target_compile_options(${target_name} PRIVATE -fvisibility=hidden -fvisibility-inlines-hidden)

    # Portable Windows binaries via MinGW (statically links standard libraries)
    if(MINGW)
        # Statically links the GCC and C++ runtimes so your .exe runs on any Windows PC
        target_link_options(${target_name} PRIVATE -static-libgcc -static-libstdc++)

        # Uncomment only if you want full static linking (use with caution regarding threads)
        # target_link_options(${target_name} PRIVATE -static)
    endif()
endfunction()

# Auto-discover subprojects (depth 1)
file(GLOB SUBPROJECT_CMAKE_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*/CMakeLists.txt"
)

foreach(cmake_file IN LISTS SUBPROJECT_CMAKE_FILES)
    get_filename_component(subproject_dir "${cmake_file}" DIRECTORY)

    if(NOT subproject_dir MATCHES "(/|\\\\)(_blueprint|thirdparty)(/|\\\\|$)")
        message(STATUS "Adding subproject: ${subproject_dir}")
        add_subdirectory("${subproject_dir}")
    endif()
endforeach()