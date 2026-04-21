cmake_minimum_required(VERSION 3.10)

project(game)

add_executable(game
	src/main.c
	src/shared.c
	src/screens.c
	src/sprite.c
	src/tilemap.c
	src/dialogue.c
	src/locale.c
	src/player.c

	# screens
	src/gameplay.c
	src/credits.c
	src/prologue.c
	src/title.c

	# third party
	src/utf8.c
	src/cJSON.c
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
		third_party/raylib-5.5_win64_msvc16/include
	)

	target_link_directories(game PRIVATE
		third_party/raylib-5.5_win64_msvc16/lib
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
		raylib
	)

	target_include_directories(game PRIVATE
		third_party/raylib-5.5_emscripten/include
	)

	target_link_directories(game PRIVATE
		third_party/raylib-5.5_emscripten/lib
	)

	set_target_properties(game PROPERTIES SUFFIX ".html")
	target_link_options(game PRIVATE -sUSE_GLFW=3 -sEXPORTED_RUNTIME_METHODS=HEAPF32 --preload-file assets --shell-file ${CMAKE_SOURCE_DIR}/minshell.html)
endif ()
