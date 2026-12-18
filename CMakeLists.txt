cmake_minimum_required(VERSION 3.10)
project(TextDigger C)

set(CMAKE_C_STANDARD 11)

set(SOURCES_BASIC
	main.c
	utils.c
)

set(HEADERS
	dfns.h
	search.h
	utils.h
)

if(WIN32)
	set(SOURCES_OS
		search_win.c
	)
elseif(UNIX)
	set(SOURCES_OS
		search_linux.c
	)
else()
	message(FATAL_ERROR "OS not supported!")
endif()

add_executable(TextDigger ${SOURCES_BASIC} ${SOURCES_OS} ${HEADERS})
