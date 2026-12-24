# Общие настройки проекта: стандарт C++17.
cmake_minimum_required(VERSION 3.21)
project(CrookedWolf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# Статическая компоновка SFML и библиотек MSVC:
set(BUILD_SHARED_LIBS OFF)
set(SFML_USE_STATIC_STD_LIBS TRUE)
set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Загрузка SFML 2.6.2 с GitHub в build/_deps.
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.2
    GIT_SHALLOW ON
)
FetchContent_MakeAvailable(SFML)


# Исходные файлы игры:
add_executable(CrookedWolf
    src/main.cpp

    src/core/Game.cpp

    src/entities/Entity.cpp
    src/entities/Player.cpp
    src/entities/Sheep.cpp
    src/entities/SheepNormal.cpp
    src/entities/SheepSteering.cpp

    src/systems/AnimationSystem.cpp
    src/systems/EntityManager.cpp
    src/systems/InputSystem.cpp
    src/systems/InversionSystem.cpp
    src/systems/SheepSpawner.cpp
    src/systems/TextureManager.cpp

    src/ui/GameOverOverlay.cpp
    src/ui/HUD.cpp
    src/ui/PauseOverlay.cpp
    src/ui/ProgressBar.cpp
    src/ui/Overlay.cpp
    src/ui/Button.cpp
)

# Кодировка исходных файлов (UTF-8):
if(MSVC)
    target_compile_options(CrookedWolf PRIVATE /utf-8)
endif()

# Каталоги заголовочных файлов:
target_include_directories(CrookedWolf PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Crooked Wolf"
)

file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Crooked Wolf/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Crooked Wolf/*.hpp"
)
foreach(HEADER_FILE IN LISTS PROJECT_HEADERS)
    get_filename_component(HEADER_DIR "${HEADER_FILE}" DIRECTORY)
    target_include_directories(CrookedWolf PRIVATE "${HEADER_DIR}")
endforeach()


# Модули SFML:
target_link_libraries(CrookedWolf PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

# Рабочий каталог при запуске из Visual Studio:
set_target_properties(CrookedWolf PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:CrookedWolf>"
)

# Копирование openal32.dll к исполняемому файлу:
if(WIN32)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(SFML_ARCH x64)
    else()
        set(SFML_ARCH x86)
    endif()

    add_custom_command(TARGET CrookedWolf POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${sfml_SOURCE_DIR}/extlibs/bin/${SFML_ARCH}/openal32.dll"
            "$<TARGET_FILE_DIR:CrookedWolf>"
    )
endif()

# Копирование ресурсов игры к исполняемому файлу:
add_custom_command(TARGET CrookedWolf POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:CrookedWolf>/assets"
)
