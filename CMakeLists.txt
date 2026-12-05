#[[
    This exists to make intellisense work across the monorepo.
]]

cmake_minimum_required(VERSION 3.10)
project(ADVENT_OF_CODE_2026 C)

#[[ The below is bad practice ]]
file(GLOB V_GLOB LIST_DIRECTORIES true "*-*")
foreach(item ${V_GLOB})
	if(IS_DIRECTORY ${item})
		add_subdirectory(${item})
	endif()
endforeach()
