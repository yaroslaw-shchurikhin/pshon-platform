#pragma once

#include <pshon/platform/open.hpp>
#include <windows.h>
#include <shellapi.h>
#include <climits>
#include <string>

namespace pshon::platform::detail {

inline launch_result open_shell(std::string_view target, decltype(&ShellExecuteW) execute) {
  if (target.size() > INT_MAX) {
    return launch_result::invalid_target;
  }
  const int size = static_cast<int>(target.size());
  const int count = MultiByteToWideChar(CP_UTF8, 0, target.data(), size, nullptr, 0);
  if (!count) {
    return launch_result::failed;
  }
  std::wstring wide(count, L'\0');
  if (MultiByteToWideChar(CP_UTF8, 0, target.data(), size, wide.data(), count) != count) {
    return launch_result::failed;
  }
  const auto status = execute(nullptr, L"open", wide.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
  return reinterpret_cast<INT_PTR>(status) > 32 ? launch_result::accepted : launch_result::failed;
}

}
