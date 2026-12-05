libcommon_inc = include_directories('include')
libcommon_types = libmaus_dep.partial_dependency(includes: true)

libcommon = static_library(
  'common',
  'source/common.c',
  include_directories: libcommon_inc,
  dependencies: [libcommon_types, libio_dep],
)

libcommon_dep = declare_dependency(
  link_with: libcommon,
  include_directories: libcommon_inc,
  dependencies: [libcommon_types, libio_dep],
)
