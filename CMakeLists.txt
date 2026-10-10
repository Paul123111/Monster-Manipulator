cmake_minimum_required(VERSION 4.0)
project(Monster_Manipulator)

set(CMAKE_CXX_STANDARD 14)

# statically linking dlls
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_link_options(-static-libgcc -static-libstdc++ -static)
endif()
set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)

# get sfml
include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.2)
FetchContent_MakeAvailable(SFML)
include_directories(MonsterManipulator)

# add files
add_executable(Monster_Manipulator
        MonsterManipulator/Actor.cpp
        MonsterManipulator/Actor.h
        MonsterManipulator/ActorStats.cpp
        MonsterManipulator/ActorStats.h
        MonsterManipulator/AudioComponent.cpp
        MonsterManipulator/AudioComponent.h
        MonsterManipulator/ColliderComponent.cpp
        MonsterManipulator/ColliderComponent.h
        MonsterManipulator/ControllerComponent.cpp
        MonsterManipulator/ControllerComponent.h
        MonsterManipulator/Draw.cpp
        MonsterManipulator/Enemy.cpp
        MonsterManipulator/Enemy.h
        MonsterManipulator/EnemySpawner.cpp
        MonsterManipulator/EnemySpawner.h
        MonsterManipulator/Engine.cpp
        MonsterManipulator/Engine.h
        MonsterManipulator/Entity.h
        MonsterManipulator/FontHolder.cpp
        MonsterManipulator/FontHolder.h
        MonsterManipulator/Ground.cpp
        MonsterManipulator/Ground.h
        MonsterManipulator/HealthBar.cpp
        MonsterManipulator/HealthBar.h
        MonsterManipulator/IAttack.h
        MonsterManipulator/IComponent.h
        MonsterManipulator/IDrawable.h
        MonsterManipulator/Input.cpp
        MonsterManipulator/IObserver.h
        MonsterManipulator/IState.h
        MonsterManipulator/MonsterManipulator.cpp
        MonsterManipulator/PhysicsComponent.cpp
        MonsterManipulator/PhysicsComponent.h
        MonsterManipulator/Player.cpp
        MonsterManipulator/Player.h
        MonsterManipulator/PlayerHolder.cpp
        MonsterManipulator/PlayerHolder.h
        MonsterManipulator/Projectile.cpp
        MonsterManipulator/Projectile.h
        MonsterManipulator/RangedAttack.cpp
        MonsterManipulator/RangedAttack.h
        MonsterManipulator/SoundHolder.cpp
        MonsterManipulator/SoundHolder.h
        MonsterManipulator/SpriteComponent.h
        MonsterManipulator/Subject.cpp
        MonsterManipulator/Subject.h
        MonsterManipulator/TextUI.cpp
        MonsterManipulator/TextUI.h
        MonsterManipulator/TextureHolder.cpp
        MonsterManipulator/TextureHolder.h
        MonsterManipulator/TilemapComponent.cpp
        MonsterManipulator/TilemapComponent.h
        MonsterManipulator/UI.cpp
        MonsterManipulator/UI.h
        MonsterManipulator/UIComponent.cpp
        MonsterManipulator/UIComponent.h
        MonsterManipulator/Update.cpp)

# add libraries
target_link_libraries(Monster_Manipulator PRIVATE sfml-graphics sfml-audio sfml-window sfml-system)
target_compile_features(Monster_Manipulator PRIVATE cxx_std_17)
if (WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET Monster_Manipulator POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_RUNTIME_DLLS:Monster_Manipulator> $<TARGET_FILE_DIR:Monster_Manipulator> COMMAND_EXPAND_LISTS)
endif()

# add resources dirs
add_custom_target(copy_graphics ALL COMMAND ${CMAKE_COMMAND}
        -E copy_directory
        "${PROJECT_SOURCE_DIR}/MonsterManipulator/graphics"
        ${PROJECT_BINARY_DIR}/graphics
)
add_custom_target(copy_sound ALL COMMAND ${CMAKE_COMMAND}
        -E copy_directory
        "${PROJECT_SOURCE_DIR}/MonsterManipulator/sound"
        ${PROJECT_BINARY_DIR}/sound
)
add_custom_target(copy_fonts ALL COMMAND ${CMAKE_COMMAND}
        -E copy_directory
        "${PROJECT_SOURCE_DIR}/MonsterManipulator/fonts"
        ${PROJECT_BINARY_DIR}/fonts
)
add_dependencies(Monster_Manipulator copy_sound copy_graphics copy_fonts)

install(TARGETS Monster_Manipulator)
