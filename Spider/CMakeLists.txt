cmake_minimum_required(VERSION 3.20)
project(Spider)
set(PostgreSQL_ADDITIONAL_VERSIONS "17")
# Устанавливаем опцию компилятора для работы с UTF-8
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /utf-8")

cmake_policy(SET CMP0079 NEW)

# Установка пути к Boost
set(BOOST_ROOT "C:/vcpkg")

# Установка пути к Gumbo
set(GUMBO_INCLUDE_DIR "c:/vcpkg/installed/x64-windows/include") # Путь к заголовочным файлам Gumbo
set(GUMBO_LIB_DIR "c:/vcpkg/installed/x64-windows/lib")         # Путь к библиотекам Gumbo

# Путь к файлам в проекте ParseIniFile относительно Spider
set(PARSE_INIFILE_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/ParseIniFile")

# Файлы для добавления из ParseIniFile в Spider
set(PARSE_INIFILE_SOURCE
    ${PARSE_INIFILE_SOURCE_DIR}/parser_ini.h
    ${PARSE_INIFILE_SOURCE_DIR}/parser_ini.cpp
)

# Путь к файлам в проекте  Spider
set(OPENSSL_INCLUDE_DIR "C:/Program Files/OpenSSL-Win64")
set(DB_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/DB")
set(CLIENT_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/HttpClient")
set(INDEXATOR_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/Indexator")
set(PARSEHTML_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/ParserHTML")

# Файлы DB для добавления в Spider
set(DB_SOURCE
    ${DB_SOURCE_DIR}/database.h
    ${DB_SOURCE_DIR}/database.cpp
)

# Файлы Indexator для добавления в Spider
set(INDEXATOR_SOURCE
    ${INDEXATOR_SOURCE_DIR}/indexator.h
    ${INDEXATOR_SOURCE_DIR}/indexator.cpp
)

# Файлы ParserHtml для добавления в Spider
set(PARSEHTML_SOURCE
    ${PARSEHTML_SOURCE_DIR}/parser_html.h
    ${PARSEHTML_SOURCE_DIR}/parser_html.cpp
)


set(PROJECT_SOURCES
        ${CLIENT_SOURCE_DIR}/client.h
        ${CLIENT_SOURCE_DIR}/client.cpp
        main.cpp
)

# Поиск и подключение Boost
#find_package(Boost 1.88.0 COMPONENTS locale REQUIRED)
find_package(Boost 1.88.0 COMPONENTS system thread locale REQUIRED)
if(Boost_FOUND)
  include_directories(${BOOST_ROOT})
endif()

find_package(OpenSSL REQUIRED)

add_executable(Spider ${PROJECT_SOURCES} ${PARSE_INIFILE_SOURCE} ${DB_SOURCE} ${INDEXATOR_SOURCE} ${PARSEHTML_SOURCE})

# Включение директорий Boost
include_directories(${Boost_INCLUDE_DIRS})
include_directories(${OPENSSL_INCLUDE_DIR})

# Связывание библиотеки Boost с проектом
target_link_libraries(Spider ${Boost_LIBRARIES} ${OPENSSL_LIBRARIES})

# Включение директорий Gumbo
include_directories(${GUMBO_INCLUDE_DIR})
target_link_libraries(Spider "${GUMBO_LIB_DIR}/gumbo.lib")


# Включение директорий Gumbo
#include_directories(${GUMBO_INCLUDE_DIR})
#target_link_libraries(Spider "${GUMBO_LIB_DIR}/gumbo.lib")

add_subdirectory(E:/C++/libpqxx-7.10.0 libpq-build)
target_compile_features(Spider PRIVATE cxx_std_20) # Включим C++20
target_link_libraries(Spider pqxx)