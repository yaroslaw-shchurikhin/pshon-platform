#pragma once
#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <optional>

namespace pshon::platform::win32 {
class single_instance_t {
 public:
  explicit single_instance_t(const wchar_t* name);
  ~single_instance_t();
  single_instance_t(const single_instance_t&) = delete;
  single_instance_t& operator=(const single_instance_t&) = delete;
  [[nodiscard]] bool is_first() const { return m_first; }

 private:
  HANDLE m_mutex = nullptr;
  bool m_first = false;
};

inline single_instance_t::single_instance_t(const wchar_t* name) {
  m_mutex = CreateMutexW(nullptr, TRUE, name);
  m_first = m_mutex != nullptr && GetLastError() != ERROR_ALREADY_EXISTS;
}

inline single_instance_t::~single_instance_t() {
  if (m_mutex != nullptr) {
    if (m_first) {
      ReleaseMutex(m_mutex);
    }
    CloseHandle(m_mutex);
  }
}

inline std::optional<DWORD> launch(const std::wstring& file, const std::wstring& params,
                                    const std::wstring& dir) {
  if (file.empty() || file.find(L'\0') != file.npos || params.find(L'\0') != params.npos ||
      dir.find(L'\0') != dir.npos) return ERROR_INVALID_PARAMETER;
  SHELLEXECUTEINFOW sei{};
  sei.cbSize = sizeof(sei);
  sei.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
  sei.lpVerb = L"open";
  sei.lpFile = file.c_str();
  sei.lpParameters = params.empty() ? nullptr : params.c_str();
  sei.lpDirectory = dir.empty() ? nullptr : dir.c_str();
  sei.nShow = SW_SHOWNORMAL;
  if (!ShellExecuteExW(&sei)) return GetLastError();
  return {};
}

struct startup_result_t {
  LSTATUS error;
  bool opened;
};

inline startup_result_t set_startup(const wchar_t* name, const std::wstring* command) {
  if (!name || !*name || (command && (command->empty() || command->size() >= MAXDWORD / sizeof(wchar_t) ||
      command->find(L'\0') != command->npos))) return {ERROR_INVALID_PARAMETER, false};
  HKEY key = nullptr;
  auto rc = RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_SET_VALUE, &key);
  if (rc != ERROR_SUCCESS) return {rc, false};
  if (command) {
    rc = RegSetValueExW(key, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(command->c_str()),
                        static_cast<DWORD>((command->size() + 1) * sizeof(wchar_t)));
  } else {
    rc = RegDeleteValueW(key, name);
    if (rc == ERROR_FILE_NOT_FOUND) rc = ERROR_SUCCESS;
  }
  RegCloseKey(key);
  return {rc, true};
}
}
#endif
