project(
  'openketai', 'c',
  version: '0.1.0',
  default_options: [
    'c_std=c23',
    'warning_level=3',
  ],
)

maus_dep = dependency(
  'maus',
  fallback: ['libmaus', 'maus_dep'],
)

subdir('libui')
subdir('launcher')

