libconfig_inc = include_directories('include')
libconfig_vendor = include_directories('vendor', is_system: true)

libconfig = static_library(
  'config',
  ['source/config.c', 'vendor/iniparser.c', 'vendor/dictionary.c'],
  include_directories: [libconfig_inc, libconfig_vendor],
  dependencies: libio_dep,
  c_args: ['-D_POSIX_C_SOURCE=200809L'],
)

libconfig_dep = declare_dependency(
  link_with: libconfig,
  include_directories: libconfig_inc,
  dependencies: libio_dep,
)
