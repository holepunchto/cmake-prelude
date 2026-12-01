cmake_minimum_required(VERSION 4.0)

find_package(cmake-prelude REQUIRED)

project(linked_library_exports C)

enable_testing()

add_library_targets(
  dep
  SOURCES
    dep.c
  EXPORTS
    dep
    dep_shared
  TYPE STATIC
  INSTALL OFF
)

target_include_directories(
  dep
  PRIVATE
    ..
)

# Linking the exports of the static library under PRIVATE also links them into
# the object library of foo, and both foo and dep export dep_shared.
add_library_targets(
  foo
  SOURCES
    foo.c
  LINK
    PRIVATE
      dep::static
      dep::exports
  EXPORTS
    foo
    dep_shared
  INSTALL OFF
)

target_include_directories(
  foo
  PRIVATE
    ..
)

add_executable(check)

target_sources(
  check
  PRIVATE
    check.c
)

target_include_directories(
  check
  PRIVATE
    ..
)

target_link_libraries(
  check
  PRIVATE
    ${CMAKE_DL_LIBS}
)

add_test(
  NAME linked-library-exports
  COMMAND check $<TARGET_FILE:foo_shared>
)
