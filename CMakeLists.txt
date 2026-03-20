cmake_minimum_required(VERSION 3.20)

# 1. Projektdefinition (Hier die Version pflegen!)
project(libSiVAL VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)

# =========================================================
#  VERSIONIERUNG & GIT
# =========================================================

set(SIVAL_BUILD_STATUS "Alpha")

# Git Informationen holen (Lokal für dieses Unterprojekt)
find_package(Git)
if(GIT_FOUND)
    # Hash holen
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        OUTPUT_VARIABLE SIVAL_GIT_HASH
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    # Build Count holen
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-list --count HEAD
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        OUTPUT_VARIABLE SIVAL_BUILD_COUNT
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
else()
    set(SIVAL_GIT_HASH "unknown")
    set(SIVAL_BUILD_COUNT "0")
endif()

# Fallback
if("${SIVAL_GIT_HASH}" STREQUAL "")
    set(SIVAL_GIT_HASH "unknown")
endif()
if("${SIVAL_BUILD_COUNT}" STREQUAL "")
    set(SIVAL_BUILD_COUNT "0")
endif()

# Zeitstempel
string(TIMESTAMP SIVAL_BUILD_DATE "%d.%m.%Y")
string(TIMESTAMP SIVAL_BUILD_TIME "%H:%M:%S")

# GENERIERUNG
# Input: version.hpp.in (liegt direkt neben dieser CMakeLists.txt)
# Output: include/sival/version.hpp (im Build-Ordner)
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/version.hpp.in"
    "${CMAKE_CURRENT_BINARY_DIR}/include/sival/version.hpp"
    @ONLY
)


# =========================================================
#  QUELLEN & HEADER
# =========================================================

set(SOURCE_FILES
    src/acousticsetup.cpp
    src/abstractions/driver.cpp
    src/abstractions/enclosure.cpp
    src/abstractions/response.cpp
    src/utils/siconverter.cpp
    src/components/driver/factory.cpp
    src/components/driver/woofer.cpp
    src/components/enclosure/factory.cpp
    src/components/enclosure/sealed.cpp
    src/components/enclosure/vented.cpp
    src/core/environment.cpp
    src/filehandler.cpp
)

set(HEADER_FILES
    include/sival/libsival.hpp
    include/sival/acousticsetup.hpp
    include/sival/abstractions/driver.hpp
    include/sival/abstractions/enclosure.hpp
    include/sival/abstractions/response.hpp

    include/sival/utils/siconverter.hpp
    include/sival/components/driver/factory.hpp
    include/sival/components/driver/woofer.hpp
    include/sival/components/enclosure/factory.hpp
    include/sival/components/enclosure/sealed.hpp
    include/sival/components/enclosure/vented.hpp
    include/sival/core/exceptions.hpp
    include/sival/core/roleconfig.hpp
    include/sival/core/environment.hpp
    include/sival/utils/filehandler.hpp
)

# =========================================================
#  TARGET DEFINITION
# =========================================================

add_library(libSiVAL SHARED
    ${SOURCE_FILES}
    ${HEADER_FILES}
    README.md
    version.hpp.in
    include/sival/utils/uuid.hpp src/utils/uuid.cpp # Damit es in der IDE sichtbar ist
)

add_library(SiVAL::libSiVAL ALIAS libSiVAL)

set_target_properties(libSiVAL PROPERTIES OUTPUT_NAME "SiVAL")

# C++23 und Export-Definition
target_compile_features(libSiVAL PUBLIC cxx_std_23)
target_compile_definitions(libSiVAL PRIVATE libSiVAL_EXPORTS)


# =========================================================
#  EXPORT HEADER GENERIERUNG
# =========================================================
include(GenerateExportHeader)
generate_export_header(libSiVAL
    BASE_NAME libSiVAL
    EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/include/sival/libsival_export.hpp"
    EXPORT_MACRO_NAME LIB_SIVAL_EXPORT
)


# =========================================================
#  INCLUDE PFADE (Der Klebstoff)
# =========================================================
target_include_directories(libSiVAL PUBLIC
    # 1. Quellcode Header
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"

    # 2. Generierte Header (libsival_export.hpp UND version.hpp)
    # Beide landen im selben Ordner-Baum im Build-Dir
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>"

    # 3. Installierte Header
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)


# =========================================================
#  INSTALLATION
# =========================================================
install(TARGETS libSiVAL
    EXPORT libsivalTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Normale Header
install(DIRECTORY include/sival
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Generierte Header (Export + Version)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/include/sival/libsival_export.hpp"
    "${CMAKE_CURRENT_BINARY_DIR}/include/sival/version.hpp"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/sival"
)




# cmake_minimum_required(VERSION 3.16)

# project(libSiVAL LANGUAGES CXX)

# set(CMAKE_CXX_STANDARD 23)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

# # Lädt die Standard-Pfade für Linux (z.B. /usr/lib)
# include(GNUInstallDirs)

# include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# # -------------------------------------------------------------------------
# # 1. Bibliothek definieren (Deine Original-Dateiliste)
# # -------------------------------------------------------------------------
# add_library(libSiVAL SHARED
#   include/sival/libsival.hpp
#   include/sival/acousticsetup.hpp             src/acousticsetup.cpp
#   include/sival/abstractions/driver.hpp       src/abstractions/driver.cpp
#   include/sival/abstractions/enclosure.hpp    src/abstractions/enclosure.cpp
#   include/sival/abstractions/response.hpp     src/abstractions/response.cpp

#   # Utilities
#   include/sival/SiVALUtils.hpp
#   include/sival/utils/siconverter.hpp         src/utils/siconverter.cpp

#   # Driver
#   include/sival/components/driver/factory.hpp   src/components/driver/factory.cpp
#   include/sival/components/driver/woofer.hpp src/components/driver/woofer.cpp

#   # Enclosure
#   include/sival/components/enclosure/factory.hpp src/components/enclosure/factory.cpp
#   include/sival/components/enclosure/sealed.hpp  src/components/enclosure/sealed.cpp
#   include/sival/components/enclosure/vented.hpp  src/components/enclosure/vented.cpp

#   include/sival/core/exceptions.hpp
#   include/sival/core/roleconfig.hpp

#   include/sival/core/environment.hpp  src/core/environment.cpp


#   README.md
#   include/sival/utils/filehandler.hpp src/filehandler.cpp
# )

# # -------------------------------------------------------------------------
# # 2. Export-Header generieren (MUSS vor der Nutzung passieren!)
# # -------------------------------------------------------------------------
# include(GenerateExportHeader)

# # Erstellt die Datei im Build-Ordner
# generate_export_header(libSiVAL
#     EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/include/sival/libsival_export.hpp"
#     EXPORT_MACRO_NAME LIB_SIVAL_EXPORT
# )

# # -------------------------------------------------------------------------
# # 3. Include-Pfade setzen (Kritischer Schritt)
# # -------------------------------------------------------------------------
# # Damit der Compiler die gerade generierte Datei auch findet.
# target_include_directories(libSiVAL PUBLIC
#     # Dein normaler Source-Code
#     ${CMAKE_CURRENT_SOURCE_DIR}/include

#     # WICHTIG: Der Ordner im Build-Verzeichnis für die generierten Dateien
#     "${CMAKE_CURRENT_BINARY_DIR}/include"
# )

# # -------------------------------------------------------------------------
# # 4. PCH setzen (Nach Generierung und Include-Pfad-Setzung)
# # -------------------------------------------------------------------------
# target_precompile_headers(libSiVAL PUBLIC
#     "${CMAKE_CURRENT_BINARY_DIR}/include/sival/libsival_export.hpp"
# )

# set_target_properties(libSiVAL PROPERTIES OUTPUT_NAME "SiVAL")

# #target_compile_definitions(libSiVAL PRIVATE LIBSIVAL_LIBRARY)
# target_compile_definitions(libSiVAL PRIVATE libSiVAL_EXPORTS)

# # --- Installations-Anweisungen ---

# install(TARGETS libSiVAL
#     EXPORT libsivalTargets
#     LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
#     ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
# )

# install(DIRECTORY include/sival
#         DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
# )

# install(FILES "${CMAKE_CURRENT_BINARY_DIR}/include/sival/libsival_export.hpp"
#     DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/sival"
# )
