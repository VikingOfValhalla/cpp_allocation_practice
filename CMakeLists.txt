

# CMake Gloabl Config
cmake_minimum_required(VERSION 3.10)
project(MyProject) # Set the project name
set(CMAKE_CXX_STANDARD 20) # Specify the C++ standard
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(EXECUTABLE_NAME cpp_program_executable)

# Link Dependencies
set(BELDUM_LIB_DIR "${CMAKE_SOURCE_DIR}/target/debug/deps") # Set the path to the C++ libraries
link_directories(${BELDUM_LIB_DIR}) # Add the path to the linker

# Create executeable
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/target/debug/build") # Set the output directory for the executable
add_executable(${EXECUTABLE_NAME} src/main.cpp) # Add the executable

##################################
# TODO: Add libraries not managed by beldum
# To add custom libraries, examples below: 
##################################

# find_package(CURL REQUIRED)
# target_link_libraries(${EXECUTABLE_NAME} PRIVATE CURL::libcurl)







##################################
# Beldum Config -- DO NOT TOUCH --
##################################

# BELDUM-HEADER-ONLY header only library

# BELDUM-STATIC-ONLY static library

# BELDUM-LINKER

