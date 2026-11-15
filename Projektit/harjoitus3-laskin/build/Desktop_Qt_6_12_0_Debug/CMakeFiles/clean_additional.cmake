# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/harjoitus3-laskin_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/harjoitus3-laskin_autogen.dir/ParseCache.txt"
  "harjoitus3-laskin_autogen"
  )
endif()
