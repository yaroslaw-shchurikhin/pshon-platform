#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <pshon/platform/open.hpp>
#include <string>

using namespace pshon::platform;
using namespace std::literals;

TEST_CASE("host receives the exact terminated slice once") {
  static int calls;
  static std::string copy;
  calls = 0;
  const std::string input = "https://example.invalid/\xd0\xaf/\xf0\x9f\x8c\x90!";
  const auto slice = std::string_view(input).substr(0, input.size() - 1);
  CHECK(open_external(slice, [](const char* target) {
    ++calls;
    copy = target;
    return true;
  }) == launch_result::accepted);
  CHECK(copy == slice);
  CHECK(calls == 1);
  CHECK(open_external(slice, [](const char*) { return false; }) == launch_result::failed);
}

TEST_CASE("invalid targets never reach a host") {
  auto host = [](const char*) { FAIL("unexpected dispatch"); return true; };
  CHECK(open_external({}, host) == launch_result::invalid_target);
  CHECK(open_external("a\0b"sv, host) == launch_result::invalid_target);
}

TEST_CASE("no implicit opener without shell") {
  if (!shell_available()) {
    CHECK(open_external("https://example.invalid") == launch_result::unsupported);
  }
}

#ifdef _WIN32
#include "../src/shell.hpp"

static INT_PTR response;

static HINSTANCE WINAPI fake_open(HWND owner, LPCWSTR verb, LPCWSTR target, LPCWSTR args,
                                  LPCWSTR directory, int show) {
  CHECK(owner == nullptr);
  CHECK(verb == L"open"sv);
  CHECK(target == L"C:\\space here\\\u042f\U0001f310"sv);
  CHECK(args == nullptr);
  CHECK(directory == nullptr);
  CHECK(show == SW_SHOWNORMAL);
  return reinterpret_cast<HINSTANCE>(response);
}

TEST_CASE("Windows uses wide open and the ShellExecute threshold") {
  const auto path = "C:\\space here\\\xd0\xaf\xf0\x9f\x8c\x90"sv;
  response = 32;
  CHECK(pshon::platform::detail::open_shell(path, fake_open) == launch_result::failed);
  response = 33;
  CHECK(pshon::platform::detail::open_shell(path, fake_open) == launch_result::accepted);
}
#endif

TEST_CASE("executable exists") {
    CHECK(std::filesystem::is_regular_file(executable_path()));
}

#ifdef _WIN32
#include <pshon/platform/windows.hpp>
TEST_CASE("instance lifetime and invalid shell arguments") {
    using namespace pshon::platform::win32;
    auto name = L"Local\\sdk-test-" + std::to_wstring(GetCurrentProcessId());
    {
        single_instance_t first(name.c_str());
        single_instance_t second(name.c_str());
        CHECK(first.is_first());
        CHECK_FALSE(second.is_first());
    }
    single_instance_t again(name.c_str());
    CHECK(again.is_first());
    CHECK(launch(L"", L"", L"") == ERROR_INVALID_PARAMETER);
    CHECK(set_startup(nullptr, nullptr).error == ERROR_INVALID_PARAMETER);
}
#endif
