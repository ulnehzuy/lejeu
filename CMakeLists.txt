cmake_minimum_required(VERSION 4.0)

project(lejeu
	VERSION 0.1.0
	DESCRIPTION "The Game"
	LANGUAGES CXX
)

# find_package(Jolt REQUIRED CONFIG)
find_package(SDL3 REQUIRED CONFIG)

add_executable(lejeu src/main.cpp)

target_compile_definitions(lejeu PRIVATE $<$<CONFIG:Debug>:LJ_DEBUG>)
target_compile_features(lejeu PRIVATE cxx_std_23)
target_compile_options(lejeu PRIVATE
	$<$<CXX_COMPILER_FRONTEND_VARIANT:GNU>:
		-Wall
		-Wextra
		-Wpedantic
	>
	$<$<CXX_COMPILER_FRONTEND_VARIANT:MSVC>:/W4>
)
target_include_directories(lejeu SYSTEM PRIVATE extern/vulkan)
target_link_libraries(lejeu PRIVATE
	# Jolt::Jolt
	SDL3::SDL3
)
