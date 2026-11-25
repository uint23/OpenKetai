libui_inc = include_directories('include')

libui = static_library(
  'ui',
  'source/ui.c',
  include_directories: libui_inc,
  dependencies: maus_dep,
)

libui_dep = declare_dependency(
  link_with: libui,
  include_directories: libui_inc,
  dependencies: maus_dep,
)

