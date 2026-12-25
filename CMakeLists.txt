# nfsmw - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(nfsmw LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Codegen needs the disc (game/default.xex). A tree without it (generated/ copied from a checkout that has it, e.g. a
# Linux build) builds that code as it is: generated/rexglue.cmake (rewritten by every codegen run) is included with
# its codegen step turned into a stamp and without its depfile (written with the other checkout's paths).
# NFSMW_CODEGEN=ON or OFF forces either; AUTO picks ON when game/default.xex exists or nothing was generated.
set(NFSMW_CODEGEN "AUTO" CACHE STRING "Run codegen in the build: ON, OFF or AUTO (when game/default.xex exists)")
set_property(CACHE NFSMW_CODEGEN PROPERTY STRINGS AUTO ON OFF)
set(_nfsmw_codegen ${NFSMW_CODEGEN})
if(_nfsmw_codegen STREQUAL "AUTO")
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/game/default.xex"
     OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/generated/default/sources.cmake")
    set(_nfsmw_codegen ON)
  else()
    set(_nfsmw_codegen OFF)
  endif()
endif()
if(_nfsmw_codegen)
  include(generated/rexglue.cmake)
else()
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/generated/rexglue.cmake" _nfsmw_rexglue)
  set(_nfsmw_codegen_command
    "COMMAND $<TARGET_FILE:rex::rexglue> codegen \${CMAKE_CURRENT_SOURCE_DIR}/nfsmw_manifest.toml")
  set(_nfsmw_codegen_depfile "DEPFILE \"\${CMAKE_CURRENT_SOURCE_DIR}/generated/default/codegen.d\"")
  string(FIND "${_nfsmw_rexglue}" "${_nfsmw_codegen_command}" _nfsmw_at_command)
  string(FIND "${_nfsmw_rexglue}" "${_nfsmw_codegen_depfile}" _nfsmw_at_depfile)
  if(_nfsmw_at_command EQUAL -1 OR _nfsmw_at_depfile EQUAL -1)
    message(FATAL_ERROR "generated/rexglue.cmake: its codegen step is not the expected one; regenerate on the disc's checkout")
  endif()
  string(REPLACE "${_nfsmw_codegen_command}"
    "COMMAND \${CMAKE_COMMAND} -E touch \"\${CMAKE_CURRENT_SOURCE_DIR}/generated/default/codegen.build.stamp\""
    _nfsmw_rexglue "${_nfsmw_rexglue}")
  string(REPLACE "${_nfsmw_codegen_depfile}" "" _nfsmw_rexglue "${_nfsmw_rexglue}")
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/rexglue_without_codegen.cmake" "${_nfsmw_rexglue}")
  message(STATUS "Codegen skipped (NFSMW_CODEGEN=${NFSMW_CODEGEN}): the generated code is built as it is")
  include("${CMAKE_CURRENT_BINARY_DIR}/rexglue_without_codegen.cmake")
endif()

# Sources
set(NFSMW_SOURCES
    src/main.cpp
    src/any360_graphics.cpp
    src/any360_system.cpp
    src/xdk_natives.cpp
    src/glyph_adapter.cpp
    src/frame_handshake.cpp  # off unless --nfsmw_handshake_native=true (docs/NATIVE_REWRITES.md, entry 1)
)

if(WIN32)
    add_executable(nfsmw WIN32 ${NFSMW_SOURCES})
else()
    add_executable(nfsmw ${NFSMW_SOURCES})
endif()

rexglue_setup_target(nfsmw)

# Any360 (github.com/GaetanVigner/Any360): its layers built from its checkout with this toolchain; the GPU goes
# through them with --any360_gpu=true (src/any360_graphics.cpp), the system calls with --any360_sys_groups=...
# (src/any360_system.cpp).
set(NFSMW_ANY360_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Any360" CACHE PATH "Any360 checkout")
add_subdirectory("${NFSMW_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
target_link_libraries(nfsmw PRIVATE any360_host_rexglue)
# The C runtime functions Any360 has natives for, bound at build time.
# Left out of the automatic picks until a route calls them or their test lands (the verify run on 0.1.1204 had 0
# calls): strncmp, the 15 number parsers. The 10 character-class functions are picked (proven on this title's code,
# fn-handler a811f881, 0 different; Any360 0.1.1324).
any360_bind_xdk_crt(nfsmw "${CMAKE_CURRENT_SOURCE_DIR}/generated/default"
    826B9A70
    826B93B0 826B93C0 826B93D0 826B93E0 826B9400 826C2E38 826C3130 826C3150
    826C3170 826C3190 826C31B0 826C3488 826C34A8 826C34C8 826C34E8)
# The pad prompts on Any360's glyph sets (src/glyph_adapter.cpp): the sets copied beside the executable.
any360_copy_glyphs(nfsmw)

# -DNFSMW_ASAN=ON: AddressSanitizer over Any360's layers and this glue (not the recompiled title), to catch heap
# corruption where it happens.
option(NFSMW_ASAN "AddressSanitizer over Any360 and the glue" OFF)
if(NFSMW_ASAN)
  foreach(_asan_target nfsmw any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_sys_ppc any360_xenos_shader)
    if(TARGET ${_asan_target})
      target_compile_options(${_asan_target} PRIVATE -fsanitize=address)
      # Mixed with uninstrumented objects (the title, the runtime): no STL container annotations.
      target_compile_definitions(${_asan_target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_VECTOR_ANNOTATION)
    endif()
  endforeach()
  # ASan's runtime defines the global operator new / delete: Any360's allocation counter leaves its own out.
  target_compile_definitions(any360_alloc_meter PRIVATE ANY360_ALLOC_METER_NO_OPERATORS)
  target_link_options(nfsmw PRIVATE -fsanitize=address)
endif()

# Line tables for Any360's code and a PDB for the executable (the recompiled title's line tables come from
# REXGLUE_RECOMP_DEBUG_INFO): profiles (any360_gpu_profile) symbolized with llvm-symbolizer.
foreach(_any360_target any360_gfx any360_gfx_vulkan any360_host_rexglue any360_sys any360_xenos_shader)
  if(TARGET ${_any360_target})
    # CodeView and the PDB are the Windows (COFF) link's; line tables everywhere.
    target_compile_options(${_any360_target} PRIVATE -gline-tables-only $<$<PLATFORM_ID:Windows>:-gcodeview>)
  endif()
endforeach()
if(WIN32)
  target_link_options(nfsmw PRIVATE "-Wl,/DEBUG")
endif()

# The runtime next to the executable (its RUNPATH is $ORIGIN); build.ps1 does it on Windows.
if(NOT WIN32)
  foreach(_rex_lib rex::runtime rex::gpu-xenos)
    if(TARGET ${_rex_lib})
      add_custom_command(TARGET nfsmw POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:nfsmw>
        VERBATIM)
    endif()
  endforeach()
endif()

# Writes the decrypted, decompressed guest image of default.xex (the input of tools/find-missing-functions.py and of
# Any360's analysis tools): cmake --build <dir> --target nfsmw_dump_image
add_executable(nfsmw_dump_image EXCLUDE_FROM_ALL tools/dump_image/main.cpp)
target_link_libraries(nfsmw_dump_image PRIVATE rex::runtime)
if(WIN32)
  add_custom_command(TARGET nfsmw_dump_image POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:rex::runtime>" "$<TARGET_FILE_DIR:nfsmw_dump_image>"
      VERBATIM)
endif()
