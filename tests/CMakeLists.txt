include(FetchContent)

# Catch2 is downloaded and built automatically on first configure (ADR 3).
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)

# Add new test files to this list as you write them.
add_executable(raytracer_tests
  test_helpers.cpp
  colour/test_colour.cpp
  light/test_light.cpp
  material/test_flat_shader.cpp
  material/test_lambert_shader.cpp
  geometry/test_ray.cpp
  geometry/test_sphere.cpp
  geometry/test_plane.cpp
  geometry/test_triangle.cpp
  scene/test_scene.cpp
  math/test_vector.cpp
  render/test_camera.cpp
  render/test_trace.cpp
  image/test_image.cpp
  io/test_png_saver.cpp
  io/test_jpeg_saver.cpp
)
# Lets any test file write #include "test_helpers.h".
target_include_directories(raytracer_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
# The PNG test reads the file back with LodePNG, and the JPEG test with stb_image.
target_link_libraries(raytracer_tests PRIVATE raytracer_core raytracer_warnings lodepng stb Catch2::Catch2WithMain)

# Registers each TEST_CASE with CTest individually.
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(raytracer_tests)
