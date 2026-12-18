#pragma once

#include <string_view>

namespace pshon::platform {

enum class launch_result { accepted, failed, invalid_target, unsupported };
using open_host = bool (*)(const char*);

[[nodiscard]] bool shell_available() noexcept;
[[nodiscard]] launch_result open_external(std::string_view target, open_host host = nullptr);

}
