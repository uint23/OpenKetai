project(
  'openketai', 'c',
  version: '0.1.0',
  default_options: [
    'c_std=c23',
    'warning_level=3',
  ],
)

add_project_arguments(
  '-DULE_SHORT_TYPE_NAMES',
  '-DOPENKETAI_ROOT="' + (meson.project_source_root() / '..' / 'root') + '"',
  '-DOPENKETAI_CONFIG_ROOT=OPENKETAI_ROOT "/etc"',
  '-DOPENKETAI_SKIN_ROOT=OPENKETAI_ROOT "/share/skins"',
  '-DOPENKETAI_FONT_ROOT=OPENKETAI_ROOT "/share/fonts"',
  '-DOPENKETAI_DEFAULT_SKIN="aero"',
  language: 'c',
)

libmaus_dep = dependency(
  'maus',
  fallback: ['libmaus', 'maus_dep'],
)

subdir('libio')
subdir('libcommon')
subdir('libconfig')
subdir('libdraw')
subdir('libui')

subdir('launcher')

