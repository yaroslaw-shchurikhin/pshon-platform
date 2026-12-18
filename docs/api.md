# API

Include `<pshon/platform/open.hpp>`. Use namespace `pshon::platform`.

`open_external(std::string_view target, open_host host = nullptr)` borrows UTF-8 bytes for one synchronous call. Approve schemes and paths first. Shell handlers can execute files. Empty input and embedded NUL return launch_result::invalid_target. A supplied bool(const char*) receives a terminated copy valid only during the call. True yields accepted and false yields failed. No retry or fallback. Allocation and host exceptions propagate.

`shell_available()` reports compiled support only. Without a host, disabled or absent shell support yields unsupported. Windows converts CP_UTF8 with flags zero (replacement for malformed sequences), rejects lengths above INT_MAX as invalid_target and returns failed for conversion errors or shell results <=32. Higher values mean accepted. Completion is unknown. No process handle is acquired.

Use a thread suitable for the host or shell. The caller manages COM initialization, scheduling and callback synchronization. Dispatch can block. No shared mutable state.

Optional desktop.hpp requires a host SDL3 dependency on macOS, Linux and Windows. Call on the main thread. data_directory(id) creates the SDL preferences folder, clipboard() copies text, and system_name() borrows SDL platform text. Empty values can indicate failure. Use SDL_GetError immediately. Tray, startup, process supervision and crash handlers remain host responsibilities.

open.hpp executable_path returns the native executable path on Windows, macOS and Linux with procfs. Empty indicates failure. Symlinks may remain. data_directory accepts an optional second SDL organization name to preserve existing locations.

On Windows use windows.hpp and -Dshell=true for win32::launch(file, params, dir) and win32::set_startup(name, command). Supply trusted native strings, quoted arguments and the desired working directory. Launch returns an optional Win32 error and owns no child handle. set_startup writes the current user's Run value, or removes it for a null command. Validate ownership before removal. Check error and opened to distinguish key-open failures. single_instance_t holds a named mutex and must be destroyed on the creating thread. is_first is false on failure or an existing instance. These operations are unavailable outside Windows.
