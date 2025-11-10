# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\FlipFlop_Birdgame_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\FlipFlop_Birdgame_autogen.dir\\ParseCache.txt"
  "FlipFlop_Birdgame_autogen"
  )
endif()
