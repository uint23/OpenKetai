libui_inc = include_directories('include')

libui = static_library(
  'ui',
  'source/ui.c',
  include_directories: libui_inc,
  c_args: ['-DOPENKETAI_ROOT="' + (meson.project_source_root() / '..' / 'root') + '"'],
  dependencies: [libmaus_dep, libdraw_dep, libio_dep],
)

libui_dep = declare_dependency(
  link_with: libui,
  include_directories: libui_inc,
  dependencies: [libmaus_dep, libdraw_dep, libio_dep],
)

