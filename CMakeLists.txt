cmake_minimum_required(VERSION 3.10)
project(TextDigger C)

set(CMAKE_C_STANDARD 11)

set(SOURCES
	main.c
	search.c
	utils.c
)


set(HEADERS
	dfns.h
	search.h
	utils.h
)

add_executable(TextDigger ${SOURCES} ${HEADERS})