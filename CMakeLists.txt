# Указывает минимальную версию CMake, необходимую для проекта.
cmake_minimum_required(VERSION 3.21)

# Объявляет проект CrookedWolf.
# LANGUAGES CXX означает, что проект использует C++.
project(CrookedWolf LANGUAGES CXX)

# Устанавливаем стандарт C++17.
set(CMAKE_CXX_STANDARD 17)

# Требуем поддержку указанного стандарта.
# CMake не должен незаметно переключаться на более старый стандарт.
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Отключаем нестандартные расширения компилятора.
# Используем обычный C++17 вместо диалектов вроде GNU C++.
set(CMAKE_CXX_EXTENSIONS OFF)

# Путь к установленному SDK SFML.
# CMake будет искать здесь файл SFMLConfig.cmake,
# который сообщает ему, как подключать библиотеку SFML.
set(SFML_DIR
    "D:/Libraries/SFML-2.6.0/lib/cmake/SFML"
    CACHE PATH "SFML CMake directory"
)

# Находим SFML версии 2.6.
# CONFIG означает, что ищем конфигурационный файл самой библиотеки.
# REQUIRED означает, что без SFML конфигурация проекта завершится ошибкой.
# COMPONENTS перечисляет необходимые модули SFML.
find_package(SFML 2.6 CONFIG
    REQUIRED
    COMPONENTS 
    graphics 
    window 
    system 
    audio
)
 
# Создаём исполняемый файл CrookedWolf.
# Все перечисленные .cpp-файлы будут скомпилированы
# и связаны в одну программу.
add_executable(CrookedWolf
    src/main.cpp

    src/Core/Game.cpp

    src/Entities/Entity.cpp
    src/Entities/Player.cpp
    src/Entities/Sheep.cpp
    src/Entities/SheepNormal.cpp
    src/entities/SheepSteering.cpp

    src/Systems/AnimationSystem.cpp
    src/Systems/EntityManager.cpp
    src/Systems/InputSystem.cpp
    src/Systems/InversionSystem.cpp
    src/Systems/SheepSpawner.cpp
    src/Systems/TextureManager.cpp

    src/ui/GameOverOverlay.cpp
    src/UI/HUD.cpp
    src/UI/PauseOverlay.cpp
    src/UI/ProgressBar.cpp
    src/UI/Overlay.cpp
    src/UI/Button.cpp
)

# Добавляем каталоги, в которых компилятор будет искать заголовки.
# PRIVATE означает, что эти настройки относятся к CrookedWolf,
# а не автоматически передаются другим целям, которые могли бы
# использовать эту цель как библиотеку.
target_include_directories(CrookedWolf PRIVATE
    # Корневая папка с заголовками.
    "${CMAKE_CURRENT_SOURCE_DIR}/include"

    # Папка с именем проекта внутри include.
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Crooked Wolf"
)

# Рекурсивно собираем пути ко всем заголовкам .h и .hpp
# внутри include/Crooked Wolf и его подпапок.
#
# CONFIGURE_DEPENDS просит CMake повторно проверить список файлов
# при следующей сборке, если состав найденных файлов изменился.
file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Crooked Wolf/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/Crooked Wolf/*.hpp"
)

# Перебираем каждый найденный заголовок.
foreach(HEADER_FILE IN LISTS PROJECT_HEADERS)
    # Из полного пути к заголовку получаем путь к его папке.
    # Например:
    # include/Crooked Wolf/systems/InversionSystem.h
    # превращается в:
    # include/Crooked Wolf/systems
    get_filename_component(HEADER_DIR "${HEADER_FILE}" DIRECTORY)

    # Добавляем папку этого заголовка в пути поиска.
    # Благодаря этому компилятор может находить заголовок
    # по одному имени файла, например InversionSystem.h.
    target_include_directories(CrookedWolf PRIVATE "${HEADER_DIR}")
endforeach()

# Подключаем библиотеки SFML к цели CrookedWolf.
# Эти модули нужны на этапе компоновки программы.
target_link_libraries(CrookedWolf PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

# После успешной сборки копируем файлы из папки sfml
# в каталог, где находится собранный исполняемый файл.
# Например, при конфигурации Debug это может быть build/Debug.
if(WIN32)
    add_custom_command(TARGET CrookedWolf POST_BUILD
        
    # Используем встроенную команду CMake для копирования папок.
        # CMAKE_SOURCE_DIR — корень проекта.
        # TARGET_FILE_DIR:CrookedWolf — каталог с CrookedWolf.exe.
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/sfml"
            "$<TARGET_FILE_DIR:CrookedWolf>"
    )
endif()

# После успешной сборки копируем игровые ресурсы (текстуры, шрифты и другие файлы, лежащие в assets):
add_custom_command(TARGET CrookedWolf POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:CrookedWolf>/assets"
)
