# pshon-platform

Dispatch approved external targets from C++20. No graphics, SDL or UI dependency.
See [integration](docs/integration.md) and [API](docs/api.md).

| Operation | Windows | macOS | Linux |
| --- | --- | --- | --- |
| URL through supplied host | Yes | Yes | Yes |
| Native URL or filesystem location without host | Optional ShellExecuteW | Unsupported | Unsupported |

Build with meson setup build, then meson test -C build. On Windows add -Dshell=true to enable the shell.

Use desktop.hpp with SDL3 for preferences, clipboard and system name. Use windows.hpp with shell=true for native activation, single-instance checks and startup registration.
