cmake_minimum_required(VERSION 3.20)
project(Finder)

set(PostgreSQL_ADDITIONAL_VERSIONS "17")

# Устанавливаем опцию компилятора для работы с UTF-8
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /utf-8")

cmake_policy(SET CMP0079 NEW)

# Путь к библиотекам Boost
set(BOOST_ROOT "C:/vcpkg/")

# Путь к файлам в проекте Spider относительно Finder
set(SPIDER_SOURCE_DIR "../Spider/src/")

# Файлы для добавления из Spyder в Finder
set(SPIDER_FILES
    ${SPIDER_SOURCE_DIR}/DB/database.h
    ${SPIDER_SOURCE_DIR}/DB/database.cpp
)

# Путь к файлам в проекте ParseIniFile относительно Finder
set(PARSE_INIFILE_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/ParseIniFile")

# Файлы для добавления из ParseIniFile в Finder
set(PARSE_INIFILE_SOURCE
    ${PARSE_INIFILE_SOURCE_DIR}/parser_ini.h
    ${PARSE_INIFILE_SOURCE_DIR}/parser_ini.cpp
)

set(FINDER_SOURCE_DIR "${CMAKE_SOURCE_DIR}/Finder/")

# Путь к файлам в проекте Spider относительно Finder
set(SERVER_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/HttpServer")

# Файлы для добавления из Spyder в Finder
set(SERVER_SOURCE
    ${SERVER_SOURCE_DIR}/server.h
)

set(PROJECT_SOURCES
    finder.h
    finder.cpp
    main.cpp
)

find_package(Boost 1.88.0 COMPONENTS locale REQUIRED)
if(Boost_FOUND)
  include_directories(${BOOST_ROOT})
endif()

message(WARNING ${PROJECT_SOURCES})
add_executable(Finder ${PROJECT_SOURCES} ${PARSE_INIFILE_SOURCE}  ${SPIDER_FILES})

# Включение директорий Boost
include_directories(${Boost_INCLUDE_DIRS})

# Связывание библиотеки Boost с проектом
target_link_libraries(Finder ${Boost_LIBRARIES})

add_subdirectory(E:/C++/libpqxx-7.10.0 libpq-build)
target_compile_features(Finder PRIVATE cxx_std_20) # Включим C++20
target_link_libraries(Finder pqxx)