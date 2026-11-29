cmake_minimum_required(VERSION 3.10)
project(JLIni)

include(GNUInstallDirs)

add_library(IniFile STATIC ./src/IniFile.h ./src/IniFile.cpp)

target_include_directories(IniFile PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

install(TARGETS
    IniFile
    ARCHIVE DESTINATION ${CMAKE_SOURCE_DIR}/lib/
)

install(FILES ./src/IniFile.h
    DESTINATION ${CMAKE_SOURCE_DIR}/lib/)