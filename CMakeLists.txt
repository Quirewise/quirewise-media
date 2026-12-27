cmake_minimum_required(VERSION 3.21)
project(QuirewiseMedia VERSION 0.9.0 LANGUAGES C)

# Media provider package. The v0.3 audio and subtitle libraries are absorbed
# under qwmedia_audio_* and qwmedia_subtitle_* namespaces.

option(QUIREWISE_BUILD_SHARED "Build Quirewise libraries as shared libraries" OFF)
if(QUIREWISE_BUILD_SHARED)
    set(QW_LIBRARY_TYPE SHARED)
else()
    set(QW_LIBRARY_TYPE STATIC)
endif()

include(CTest)
include(GNUInstallDirs)

if(NOT TARGET Quirewise::Core)
    if(QUIREWISE_CORE_SOURCE_DIR)
        add_subdirectory("${QUIREWISE_CORE_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/quirewise-core")
    else()
        find_package(QuirewiseCore CONFIG REQUIRED)
    endif()
endif()
if(NOT TARGET Quirewise::Types)
    if(QUIREWISE_TYPES_SOURCE_DIR)
        add_subdirectory("${QUIREWISE_TYPES_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/quirewise-types")
    else()
        find_package(QuirewiseTypes CONFIG REQUIRED)
    endif()
endif()
if(NOT TARGET Quirewise::Deflate)
    if(QUIREWISE_DEFLATE_SOURCE_DIR)
        add_subdirectory("${QUIREWISE_DEFLATE_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/quirewise-deflate")
    else()
        find_package(QuirewiseDeflate CONFIG REQUIRED)
    endif()
endif()
if(NOT TARGET Quirewise::Lzma)
    if(QUIREWISE_LZMA_SOURCE_DIR)
        add_subdirectory("${QUIREWISE_LZMA_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/quirewise-lzma")
    else()
        find_package(QuirewiseLzma CONFIG REQUIRED)
    endif()
endif()
if(NOT TARGET Quirewise::Crypto)
    if(QUIREWISE_CRYPTO_SOURCE_DIR)
        add_subdirectory("${QUIREWISE_CRYPTO_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/quirewise-crypto")
    else()
        find_package(QuirewiseCrypto CONFIG REQUIRED)
    endif()
endif()

file(GLOB_RECURSE QW_MEDIA_ABSORBED CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/*.c")

add_library(quirewise_media ${QW_LIBRARY_TYPE}
    src/audio_provider.c
    src/audio_reader.c
    src/subtitle_provider.c
    src/subtitle_reader.c
    ${QW_MEDIA_ABSORBED})
add_library(Quirewise::Media ALIAS quirewise_media)
set_target_properties(quirewise_media PROPERTIES
    EXPORT_NAME Media
    POSITION_INDEPENDENT_CODE ON
    C_STANDARD 11
    C_STANDARD_REQUIRED ON)
target_compile_features(quirewise_media PUBLIC c_std_11)
target_compile_definitions(quirewise_media PRIVATE
    QUIREWISE_PLATFORM_UNICODE_C_IMPLEMENTATION=1
    QUIREWISE_MEDIA_PLATFORM_UNICODE_C_IMPLEMENTATION=1
    QUIREWISE_ENCRYPTED_MUSIC_PARSER_ONLY=1
    QUIREWISE_MEDIA_ENCRYPTED_MUSIC_PARSER_ONLY=1)
target_include_directories(quirewise_media
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/audio/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/audio/src/core"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/audio/src/formats/audio"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/audio/src/backends"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/subtitle/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/subtitle/src/core"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/subtitle/src/formats/subtitle"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/subtitle/src/formats/text")
target_link_libraries(quirewise_media
    PUBLIC Quirewise::Core Quirewise::Types Quirewise::Deflate Quirewise::Lzma Quirewise::Crypto)
if(UNIX)
    target_link_libraries(quirewise_media PRIVATE m)
endif()

include(CMakePackageConfigHelpers)
install(TARGETS quirewise_media EXPORT QuirewiseMediaTargets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(DIRECTORY include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    PATTERN "internal" EXCLUDE)
install(FILES LICENSE README.md
    DESTINATION "${CMAKE_INSTALL_DATADIR}/doc/QuirewiseMedia")
install(EXPORT QuirewiseMediaTargets
    FILE QuirewiseMediaTargets.cmake
    NAMESPACE Quirewise::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseMedia")
configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/QuirewiseMediaConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseMediaConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseMedia")
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseMediaConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseMediaConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/QuirewiseMediaConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QuirewiseMedia")

if(MSVC)
    target_compile_options(quirewise_media PRIVATE /W4)
else()
    target_compile_options(quirewise_media PRIVATE -Wall -Wextra -Wpedantic
        -Wshadow -Wstrict-prototypes -Wmissing-prototypes)
endif()

if(BUILD_TESTING)
    function(qw_media_test name source)
        add_executable(${name} ${source})
        target_compile_features(${name} PRIVATE c_std_11)
        target_include_directories(${name} PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/audio/src"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/audio/src/core"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/audio/src/formats/audio"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/audio/src/backends"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/subtitle/src"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/subtitle/src/core"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/subtitle/src/formats/subtitle"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/v03/subtitle/src/formats/text")
        target_link_libraries(${name} PRIVATE Quirewise::Media)
        if(WIN32 AND QUIREWISE_BUILD_SHARED)
            # The loader does not search sibling/subdirectory build paths by
            # itself.  Give each test the built Media and Core DLL directories
            # without changing install layout or requiring a manual PATH.
            set(_qw_media_test_runtime
                "$<TARGET_FILE_DIR:quirewise_media>")
            foreach(_qw_media_runtime_target IN ITEMS
                    quirewise_core Quirewise::Core)
                if(TARGET ${_qw_media_runtime_target})
                    list(APPEND _qw_media_test_runtime
                        "$<TARGET_FILE_DIR:${_qw_media_runtime_target}>")
                endif()
            endforeach()
            list(APPEND _qw_media_test_runtime "$ENV{PATH}")
            add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}" -E env
                "PATH=${_qw_media_test_runtime}" "$<TARGET_FILE:${name}>")
        else()
            add_test(NAME ${name} COMMAND ${name})
        endif()
    endfunction()

    qw_media_test(quirewise_media_audio_fuzz_smoke tests/audio_fuzz_smoke.c)
    qw_media_test(quirewise_media_audio_aes tests/test_aes.c)
    qw_media_test(quirewise_media_audio_kgm tests/encrypted_music_kgm_test.c)
    qw_media_test(quirewise_media_audio_wave tests/wave_pcm_test.c)
    qw_media_test(quirewise_media_subtitle_fuzz_smoke tests/subtitle_fuzz_smoke.c)
    qw_media_test(quirewise_media_subtitle_srt tests/srt_parse_test.c)
    qw_media_test(quirewise_media_subtitle_ttml_parse tests/ttml_parse_test.c)
    qw_media_test(quirewise_media_subtitle_ttml_write tests/subtitle_ttml_write_test.c)
    qw_media_test(quirewise_media_subtitle_write tests/subtitle_write_test.c)
    qw_media_test(quirewise_media_subtitle_timeline tests/subtitle_timeline_test.c)
    qw_media_test(quirewise_media_subtitle_ass_style tests/ass_style_test.c)
    qw_media_test(quirewise_media_subtitle_ass_speaker tests/ass_speaker_test.c)
endif()
