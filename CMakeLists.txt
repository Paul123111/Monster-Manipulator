cmake_minimum_required(VERSION 3.31.6)
project(Monster_Manipulator)

set(CMAKE_CXX_STANDARD 14)

# statically linking dlls
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_link_options(-static-libgcc -static-libstdc++ -static)
endif()
if(UNIX AND NOT APPLE)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-rpath,'$ORIGIN/lib'")
endif()
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_INSTALL_RUNTIME_ONLY TRUE CACHE BOOL "" FORCE)
set(SFML_SKIP_INSTALL ON CACHE BOOL "" FORCE)

# get sfml
include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.2)
FetchContent_MakeAvailable(SFML)
include_directories(MonsterManipulator)

# add files
add_executable(Monster_Manipulator
        MonsterManipulator/src/entities/Actor.cpp
        MonsterManipulator/src/entities/Actor.h
        MonsterManipulator/src/entities/ActorStats.cpp
        MonsterManipulator/src/entities/ActorStats.h
        MonsterManipulator/src/components/AudioComponent.cpp
        MonsterManipulator/src/components/AudioComponent.h
        MonsterManipulator/src/components/ColliderComponent.cpp
        MonsterManipulator/src/components/ColliderComponent.h
        MonsterManipulator/src/engine/Draw.cpp
        MonsterManipulator/src/entities/Enemy.cpp
        MonsterManipulator/src/entities/Enemy.h
        MonsterManipulator/src/entities/EnemySpawner.cpp
        MonsterManipulator/src/entities/EnemySpawner.h
        MonsterManipulator/src/engine/Engine.cpp
        MonsterManipulator/src/engine/Engine.h
        MonsterManipulator/src/entities/Entity.h
        MonsterManipulator/src/holders/FontHolder.cpp
        MonsterManipulator/src/holders/FontHolder.h
        MonsterManipulator/src/gameobjects/Ground.cpp
        MonsterManipulator/src/gameobjects/Ground.h
        MonsterManipulator/src/gameobjects/HealthBar.cpp
        MonsterManipulator/src/gameobjects/HealthBar.h
        MonsterManipulator/src/attacks/IAttack.h
        MonsterManipulator/src/components/IComponent.h
        MonsterManipulator/src/engine/IDrawable.h
        MonsterManipulator/src/engine/Input.cpp
        MonsterManipulator/src/observer/IObserver.h
        MonsterManipulator/MonsterManipulator.cpp
        MonsterManipulator/src/components/PhysicsComponent.cpp
        MonsterManipulator/src/components/PhysicsComponent.h
        MonsterManipulator/src/entities/Player.cpp
        MonsterManipulator/src/entities/Player.h
        MonsterManipulator/src/holders/PlayerHolder.cpp
        MonsterManipulator/src/holders/PlayerHolder.h
        MonsterManipulator/src/attacks/Projectile.cpp
        MonsterManipulator/src/attacks/Projectile.h
        MonsterManipulator/src/attacks/RangedAttack.cpp
        MonsterManipulator/src/attacks/RangedAttack.h
        MonsterManipulator/src/holders/SoundHolder.cpp
        MonsterManipulator/src/holders/SoundHolder.h
        MonsterManipulator/src/components/SpriteComponent.h
        MonsterManipulator/src/observer/Subject.cpp
        MonsterManipulator/src/observer/Subject.h
        MonsterManipulator/src/ui/TextUI.cpp
        MonsterManipulator/src/ui/TextUI.h
        MonsterManipulator/src/holders/TextureHolder.cpp
        MonsterManipulator/src/holders/TextureHolder.h
        MonsterManipulator/src/components/TilemapComponent.cpp
        MonsterManipulator/src/components/TilemapComponent.h
        MonsterManipulator/src/ui/UI.cpp
        MonsterManipulator/src/ui/UI.h
        MonsterManipulator/src/components/UIComponent.cpp
        MonsterManipulator/src/components/UIComponent.h
        MonsterManipulator/src/engine/Update.cpp)

# add libraries
target_link_libraries(Monster_Manipulator PRIVATE sfml-graphics sfml-audio sfml-window sfml-system)
target_compile_features(Monster_Manipulator PRIVATE cxx_std_17)
target_compile_definitions(Monster_Manipulator PRIVATE SFML_STATIC)
if (WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET Monster_Manipulator POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_RUNTIME_DLLS:Monster_Manipulator> $<TARGET_FILE_DIR:Monster_Manipulator> COMMAND_EXPAND_LISTS)
endif()

# add resources dirs
add_custom_target(copy_resources ALL COMMAND ${CMAKE_COMMAND}
        -E copy_directory
        "${PROJECT_SOURCE_DIR}/MonsterManipulator/res"
        "${PROJECT_BINARY_DIR}"
)
add_dependencies(Monster_Manipulator copy_resources)

set(CPACK_PACKAGE_NAME "Monster-Manipulator")
set(CPACK_PACKAGE_VERSION "1.0.1")

if(WIN32)
    install(TARGETS Monster_Manipulator DESTINATION .)
    install(FILES $<TARGET_RUNTIME_DLLS:Monster_Manipulator> DESTINATION .)
    install(DIRECTORY "${PROJECT_SOURCE_DIR}/MonsterManipulator/res/" DESTINATION .)
    set(CPACK_GENERATOR "ZIP")
endif()

if(UNIX AND NOT APPLE)
    # add some audio libs with the build
    find_package(OpenAL REQUIRED)
    get_filename_component(OPENAL_REAL_PATH "${OPENAL_LIBRARY}" REALPATH)
    install(FILES ${OPENAL_REAL_PATH} DESTINATION "lib" RENAME libopenal.so.1)
    find_library(FLAC_LIBRARY NAMES flac FLAC)
    file(REAL_PATH "${FLAC_LIBRARY}" FLAC_RESOLVED_PATH)
    install(FILES "${FLAC_RESOLVED_PATH}" DESTINATION "lib" RENAME libFLAC.so.8)
    find_library(SNDIO_LIBRARY NAMES sndio)
    file(REAL_PATH "${SNDIO_LIBRARY}" SNDIO_RESOLVED_PATH)
    install(FILES "${SNDIO_RESOLVED_PATH}" DESTINATION "lib" RENAME libsndio.so.7)

    # make launch.sh to start the game
    set(LAUNCH_SCRIPT_PATH "${CMAKE_BINARY_DIR}/launch.sh")
    file(WRITE "${CMAKE_BINARY_DIR}/launch.sh" [[
#!/bin/bash
CURRENT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
export LD_LIBRARY_PATH="$CURRENT_DIR/lib:$LD_LIBRARY_PATH"
"$CURRENT_DIR/Monster_Manipulator"
]])

    # Install the launcher file into the root of your dist package folder
    install(FILES "${LAUNCH_SCRIPT_PATH}" 
        DESTINATION . 
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE
    )

    install(TARGETS Monster_Manipulator RUNTIME DESTINATION .)

    install(DIRECTORY "${PROJECT_SOURCE_DIR}/MonsterManipulator/res/" DESTINATION .)
    set(CPACK_GENERATOR "TGZ;ZIP")
endif()

include(CPack)
