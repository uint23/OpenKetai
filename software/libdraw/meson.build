libdraw_math = meson.get_compiler('c').find_library('m')
libdraw_inc = include_directories('include')

libdraw = static_library(
  'draw',
  ['source/draw.c', 'source/image.c', 'source/patch.c'],
  include_directories: [libdraw_inc, include_directories('vendor', is_system: true)],
  dependencies: [libmaus_dep, libio_dep, libcommon_dep, libdraw_math],
)

libdraw_dep = declare_dependency(
  link_with: libdraw,
  include_directories: libdraw_inc,
  dependencies: [libmaus_dep, libio_dep, libcommon_dep, libdraw_math],
)

