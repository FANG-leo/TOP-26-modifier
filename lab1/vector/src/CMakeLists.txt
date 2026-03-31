add_executable(vector_app)

target_sources(
  vector_app
  PRIVATE main.cpp
  PRIVATE
    FILE_SET HEADERS
    BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/../include
    FILES ${CMAKE_CURRENT_SOURCE_DIR}/../include/vector/vector.hpp
)

target_compile_features(vector_app PRIVATE cxx_std_17)
set_target_properties(vector_app PROPERTIES CXX_EXTENSIONS OFF)

target_compile_options(vector_app PRIVATE -Wall -Wextra -Werror -Wno-unused-parameter)

target_link_libraries(vector_app PRIVATE fmt::fmt)
