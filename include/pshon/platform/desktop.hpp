#pragma once
#include <SDL3/SDL.h>
#include <filesystem>
#include <memory>
#include <string>

namespace pshon::platform {
inline std::filesystem::path data_directory(const char* id, const char* organization = nullptr) {
    std::unique_ptr<char, decltype(&SDL_free)> path(SDL_GetPrefPath(organization, id), SDL_free);
    if (!path) return {};
    std::u8string p(path.get(), path.get() + SDL_strlen(path.get()));
    return std::filesystem::path(p);
}
inline std::string clipboard() {
    std::unique_ptr<char, decltype(&SDL_free)> text(SDL_GetClipboardText(), SDL_free);
    return text ? text.get() : "";
}
inline const char* system_name() { return SDL_GetPlatform(); }
}
