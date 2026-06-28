cmake_minimum_required(VERSION 3.13)
project(ArtemisExercise)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(assignment src/GameOfLife.cpp)
target_include_directories(assignment PUBLIC include)

add_executable(assignment_main src/main.cpp)
target_link_libraries(assignment_main assignment)

####################################################################
### Entfernen Sie die Kommentare vor den folgenden Zeilen, falls Sie die Tests lokal ausführen möchten.
### Um die Tests auszuführen, müssen Sie das Projekt neu bauen und anschließend die entsprechende Konfiguration auswählen.
### In CLion geht dies über das Dropdown-Menü links neben dem „Run“-Button – hier die Konfiguration „GOLtests“ auswählen.
### In golTester.cpp finden Sie die einzelnen Testfälle.
###
### Bevor Sie Ihr Projekt pushen, müssen Sie die folgenden Zeilen wieder auskommentieren, da Artemis nicht weiß,
### welche Konfiguration ausgeführt werden soll.
###
### Falls Sie Catch2 bereits lokal installiert haben, müssen Sie die FetchContent-Abschnitte nicht aktivieren.
####################################################################

#Include(FetchContent)
#FetchContent_Declare(
#        Catch2
#        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
#        GIT_TAG        v3.4.0
#)
#FetchContent_MakeAvailable(Catch2)

#add_executable(GOLtests src/golTester.cpp)
#target_link_libraries(GOLtests PUBLIC assignment Catch2::Catch2WithMain)