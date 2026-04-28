cmake_minimum_required(VERSION 3.10)

project(game)

add_executable(game
	# main
	src/main.c

	# core
	src/core/sprite.c
	src/core/tilemap.c

	# game
	src/game/shared.c
	src/game/locale.c
	src/game/screens.c
	src/game/dialogue.c
	src/game/player.c

	# game screens
	src/game/title.c
	src/game/prologue.c
	src/game/gameplay.c
	src/game/credits.c

	# embedded third party code
	src/embed/cJSON.c
	src/embed/utf8.c
)

target_include_directories(game PRIVATE
	src src/embed
)

add_custom_command(
	TARGET game PRE_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:game>/assets
)

if (WIN32)
	target_link_libraries(game PRIVATE
		raylib winmm
	)

	target_include_directories(game PRIVATE
		third_party/raylib-6.0_win64_msvc16/include
	)

	target_link_directories(game PRIVATE
		third_party/raylib-6.0_win64_msvc16/lib
	)
endif ()

if (LINUX)
	target_link_libraries(game PRIVATE
		raylib m X11
	)
endif ()

if (EMSCRIPTEN)
	target_compile_definitions(game PRIVATE PLATFORM_WEB=1)

	target_link_libraries(game PRIVATE
		raylib.web
	)

	target_include_directories(game PRIVATE
		third_party/raylib-6.0_webassembly/include
	)

	target_link_directories(game PRIVATE
		third_party/raylib-6.0_webassembly/lib
	)

	set_target_properties(game PROPERTIES SUFFIX ".html")
	target_link_options(game PRIVATE -sUSE_GLFW=3 -sEXPORTED_RUNTIME_METHODS=HEAPF32 --preload-file assets --shell-file ${CMAKE_SOURCE_DIR}/minshell.html)
endif ()
