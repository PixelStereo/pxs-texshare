cmake_minimum_required(VERSION 3.21)
project(pxs-texshare VERSION 0.1.0 LANGUAGES CXX DESCRIPTION "Local GPU texture sharing")

if(TARGET pxs-texshare::syphon OR TARGET pxs-texshare::spout)
    return()
endif()

option(PXS_TEXSHARE_SYPHON "Build Syphon on macOS" ON)
option(PXS_TEXSHARE_SPOUT "Build Spout on Windows" ON)
option(PXS_TEXSHARE_BUILD_TESTS "Build the pxs-texshare tests" ${PROJECT_IS_TOP_LEVEL})
option(PXS_TEXSHARE_WARNINGS_AS_ERRORS "Treat warnings of pxs-texshare's own sources as errors (CI)" OFF)
option(PXS_TEXSHARE_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer (GCC, Clang)" OFF)

if(NOT APPLE OR IOS)
    set(PXS_TEXSHARE_SYPHON OFF)
endif()
if(NOT WIN32)
    set(PXS_TEXSHARE_SPOUT OFF)
endif()

# Warnings and sanitizers apply to pxs-texshare's own targets only, never to a consumer (they are PRIVATE).
function(pxs_texshare_harden target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8 $<$<BOOL:${PXS_TEXSHARE_WARNINGS_AS_ERRORS}>:/WX>)
        # The standard C functions Microsoft marks deprecated (_wgetenv) are used on purpose
        target_compile_definitions(${target} PRIVATE _CRT_SECURE_NO_WARNINGS)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wshadow $<$<BOOL:${PXS_TEXSHARE_WARNINGS_AS_ERRORS}>:-Werror>)
        if(PXS_TEXSHARE_SANITIZE)
            target_compile_options(${target} PRIVATE -fsanitize=address,undefined -fno-sanitize-recover=undefined
                                   -fno-omit-frame-pointer)
            target_link_options(${target} PUBLIC -fsanitize=address,undefined)
        endif()
    endif()
endfunction()

# One static library per module.
function(pxs_texshare_module name)
    add_library(pxs_texshare_${name} STATIC ${ARGN})
    add_library(pxs-texshare::${name} ALIAS pxs_texshare_${name})
    set_target_properties(pxs_texshare_${name} PROPERTIES EXPORT_NAME ${name} POSITION_INDEPENDENT_CODE ON CXX_EXTENSIONS OFF
                          CXX_VISIBILITY_PRESET hidden VISIBILITY_INLINES_HIDDEN ON)
    target_compile_features(pxs_texshare_${name} PUBLIC cxx_std_17)
    target_include_directories(pxs_texshare_${name} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
    pxs_texshare_harden(pxs_texshare_${name})
endfunction()

if(PXS_TEXSHARE_SYPHON)
    enable_language(C OBJC OBJCXX)
    set(syphon_dir ${CMAKE_CURRENT_SOURCE_DIR}/third_party/syphon)
    # The sources import <Syphon/...>: expose the headers under this prefix.
    file(GLOB syphon_headers "${syphon_dir}/*.h")
    file(COPY ${syphon_headers} DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/syphon-include/Syphon")
    file(GLOB syphon_sources "${syphon_dir}/*.m" "${syphon_dir}/*.c")
    # Metal only: the OpenGL servers and clients are not built
    list(FILTER syphon_sources EXCLUDE REGEX
         "SyphonMetalServer|OpenGL|GLShader|GLVertices|RendererGL|RendererCoreGL|RendererLegacyGL|IOSurfaceImageCore|IOSurfaceImageLegacy|SyphonServer\\.m|SyphonClient\\.m|SyphonImage\\.m|SyphonCGL")
    add_library(pxs_texshare_syphon_sdk STATIC ${syphon_sources})
    set_target_properties(pxs_texshare_syphon_sdk PROPERTIES POSITION_INDEPENDENT_CODE ON EXPORT_NAME syphon_sdk)
    target_include_directories(pxs_texshare_syphon_sdk PRIVATE ${syphon_dir} "${CMAKE_CURRENT_BINARY_DIR}/syphon-include")
    target_compile_options(pxs_texshare_syphon_sdk PRIVATE -w "SHELL:-include ${syphon_dir}/Syphon_Prefix.pch"
                           "$<$<COMPILE_LANGUAGE:OBJC>:-fobjc-arc>")
    target_compile_definitions(pxs_texshare_syphon_sdk PRIVATE SYPHON_CORE_SHARE)

    pxs_texshare_module(syphon src/syphon.mm)
    target_include_directories(pxs_texshare_syphon SYSTEM PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/syphon-include")
    target_compile_options(pxs_texshare_syphon PRIVATE -fobjc-arc)
    target_link_libraries(pxs_texshare_syphon PRIVATE pxs_texshare_syphon_sdk
                          "-framework Foundation" "-framework Cocoa" "-framework Metal" "-framework IOSurface"
                          "-framework CoreVideo")
endif()

if(PXS_TEXSHARE_SPOUT)
    set(spout_dir ${CMAKE_CURRENT_SOURCE_DIR}/third_party/spout2/SPOUTSDK)
    # SpoutDX only (Direct3D 11): the SDK's OpenGL interop is not built
    add_library(pxs_texshare_spout_sdk STATIC
        ${spout_dir}/SpoutGL/SpoutCopy.cpp ${spout_dir}/SpoutGL/SpoutDirectX.cpp ${spout_dir}/SpoutGL/SpoutFrameCount.cpp
        ${spout_dir}/SpoutGL/SpoutSenderNames.cpp ${spout_dir}/SpoutGL/SpoutSharedMemory.cpp
        ${spout_dir}/SpoutGL/SpoutUtils.cpp ${spout_dir}/SpoutDirectX/SpoutDX/SpoutDX.cpp)
    set_target_properties(pxs_texshare_spout_sdk PROPERTIES EXPORT_NAME spout_sdk)
    target_include_directories(pxs_texshare_spout_sdk SYSTEM PUBLIC
        $<BUILD_INTERFACE:${spout_dir}/SpoutGL> $<BUILD_INTERFACE:${spout_dir}/SpoutDirectX/SpoutDX>)
    target_link_libraries(pxs_texshare_spout_sdk PUBLIC d3d11 dxgi)

    pxs_texshare_module(spout src/spout.cpp)
    target_link_libraries(pxs_texshare_spout PRIVATE pxs_texshare_spout_sdk)
endif()

if(PXS_TEXSHARE_BUILD_TESTS AND TARGET pxs-texshare::syphon)
    enable_testing()
    add_executable(test_syphon test/syphon.mm)
    target_compile_options(test_syphon PRIVATE -fobjc-arc)
    target_link_libraries(test_syphon PRIVATE pxs-texshare::syphon "-framework Foundation" "-framework Metal")
    add_test(NAME syphon COMMAND test_syphon)
    set_tests_properties(syphon PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 30)
endif()
