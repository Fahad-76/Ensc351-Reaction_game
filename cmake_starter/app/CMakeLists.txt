# Build the app, using the HAL

include_directories(include)
file(GLOB MY_SOURCES "src/*.c")
add_executable(Reaction_game ${MY_SOURCES})

# Make use of the HAL library
target_link_libraries(Reaction_game LINK_PRIVATE hal)

# Copy executable to final location (change `hello_world` to project name as needed)
add_custom_command(TARGET Reaction_game POST_BUILD 
  COMMAND "${CMAKE_COMMAND}" -E copy 
     "$<TARGET_FILE:Reaction_game>"
     "~/ensc351/work/as1/cmake starter/app/src/Reaction_game" 
  COMMENT "Copying ARM executable to public NFS directory")
