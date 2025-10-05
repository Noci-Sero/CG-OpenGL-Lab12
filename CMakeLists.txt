cmake_minimum_required(VERSION 3.20)
project(OpenGLFirstProject LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glew CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

file(GLOB SRC_FILES
  "${CMAKE_SOURCE_DIR}/src/*.cpp"
  "${CMAKE_SOURCE_DIR}/src/Libs/*.cpp"
)
add_executable(Lab12_OpenGL ${SRC_FILES})

target_include_directories(Lab12_OpenGL PRIVATE
  ${CMAKE_SOURCE_DIR}/src
  ${CMAKE_SOURCE_DIR}/src/Libs
)

target_link_libraries(Lab12_OpenGL PRIVATE
  OpenGL::GL
  glfw
  GLEW::GLEW
  glm::glm
)

if(APPLE)
  target_compile_definitions(Lab12_OpenGL PRIVATE GL_SILENCE_DEPRECATION)
  target_link_libraries(Lab12_OpenGL PRIVATE
    "-framework Cocoa" "-framework IOKit" "-framework CoreVideo"
  )
endif()

# Copy shaders next to the binary
add_custom_target(copy_shaders ALL
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/Shaders
          $<TARGET_FILE_DIR:Lab12_OpenGL>/Shaders)
add_dependencies(Lab12_OpenGL copy_shaders)

# Copy textures next to the binary
add_custom_target(copy_textures ALL
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/Textures
          $<TARGET_FILE_DIR:Lab12_OpenGL>/Textures)
add_dependencies(Lab12_OpenGL copy_textures)

# Copy models next to the binary
add_custom_target(copy_models ALL
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/Models
          $<TARGET_FILE_DIR:Lab12_OpenGL>/Models)
add_dependencies(Lab12_OpenGL copy_models)
