libdraw_inc = include_directories('include')

libdraw = static_library(
  'draw',
  'source/draw.c',
  include_directories: libdraw_inc,
  dependencies: libmaus_dep,
)

libdraw_dep = declare_dependency(
  link_with: libdraw,
  include_directories: libdraw_inc,
  dependencies: libmaus_dep,
)

