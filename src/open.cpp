#include <pshon/platform/open.hpp>

#include <string>

#ifdef PSHON_WINDOWS_SHELL
#include "shell.hpp"
#endif

namespace pshon::platform {

bool shell_available() noexcept {
#ifdef PSHON_WINDOWS_SHELL
  return true;
#else
  return false;
#endif
}

launch_result open_external(std::string_view target, open_host host) {
  if (target.empty() || target.find('\0') != target.npos) {
    return launch_result::invalid_target;
  }
  if (host) {
    return host(std::string(target).c_str()) ? launch_result::accepted : launch_result::failed;
  }
#ifdef PSHON_WINDOWS_SHELL
  return detail::open_shell(target, ShellExecuteW);
#else
  return launch_result::unsupported;
#endif
}

}

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace pshon::platform {
std::filesystem::path executable_path() {
#if defined(_WIN32)
    std::wstring buffer(32768, L'\0');
    auto count = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
    if (!count || count >= buffer.size()) return {};
    buffer.resize(count);
    return std::filesystem::path(buffer);
#elif defined(__APPLE__)
    std::uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    std::string path(size, '\0');
    if (_NSGetExecutablePath(path.data(), &size)) return {};
    return std::filesystem::path(path.c_str());
#elif defined(__linux__)
    std::error_code error;
    return std::filesystem::read_symlink("/proc/self/exe", error);
#else
    return {};
#endif
}
}
