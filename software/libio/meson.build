libio_inc = include_directories('include')

libio = static_library(
  'io',
  'source/io.c',
  include_directories: libio_inc,
)

libio_dep = declare_dependency(
  link_with: libio,
  include_directories: libio_inc,
)

