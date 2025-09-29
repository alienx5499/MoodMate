cmake_minimum_required(VERSION 3.16)
project(MoodMate LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(moodmate
  src/main.cpp
  src/MoodEntry.hpp
  src/FileStorage.cpp
  src/FileStorage.hpp
  src/AffirmationEngine.cpp
  src/AffirmationEngine.hpp
  src/Summary.cpp
  src/Summary.hpp
)

target_include_directories(moodmate PRIVATE src)


