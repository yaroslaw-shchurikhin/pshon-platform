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
