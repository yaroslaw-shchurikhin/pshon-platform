project('pshon-platform', 'cpp', version : '1.0.0', meson_version : '>=1.1',
  default_options : ['cpp_std=c++20', 'warning_level=3'])
inc = include_directories('include')
deps = []
if host_machine.system() == 'windows' and get_option('shell')
  deps += meson.get_compiler('cpp').find_library('shell32')
  deps += meson.get_compiler('cpp').find_library('advapi32')
endif
lib = static_library('pshon-platform', 'src/open.cpp', include_directories : inc,
  cpp_args : deps.length() > 0 ? ['-DPSHON_WINDOWS_SHELL'] : [], dependencies : deps)
pshon_platform_dep = declare_dependency(link_with : lib, include_directories : inc, dependencies : deps)
meson.override_dependency('pshon-platform', pshon_platform_dep)
if not get_option('tests').disable_auto_if(meson.is_subproject()).disabled()
  subdir('tests')
endif
