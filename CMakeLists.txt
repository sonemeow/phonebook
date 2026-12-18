cmake_minimum_required(VERSION 3.16)
project(phonebook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_executable(phonebook
    main.cpp
    core/Contact.h
    core/Validators.h
    core/Validators.cpp
    core/IContactStorage.h
    core/FileStorage.h
    core/FileStorage.cpp
)

target_include_directories(phonebook PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(phonebook PRIVATE Qt6::Core)