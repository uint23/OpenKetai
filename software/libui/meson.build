libui_inc = include_directories('include')

libui = static_library(
  'ui',
  ['source/ui.c', 'source/skin.c'],
  include_directories: libui_inc,
  dependencies: [libmaus_dep, libdraw_dep, libio_dep, libconfig_dep, libcommon_dep],
)

libui_dep = declare_dependency(
  link_with: libui,
  include_directories: libui_inc,
  dependencies: [libmaus_dep, libdraw_dep, libio_dep, libconfig_dep, libcommon_dep],
)

