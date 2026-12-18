# Integration

Place the source in subprojects/pshon-platform. After publication substitute the full release SHA in subprojects/pshon-platform.wrap.

```ini
[wrap-git]
url = https://github.com/yaroslaw-shchurikhin/pshon-platform.git
revision = FULL_RELEASE_SHA
```

Use the following dependency for Windows shell clients. Omit default_options for callback clients. Ensure the first configuration enables shell support for every caller that needs it.

```meson
external_dep = dependency('pshon-platform', version : '>=1.0.0',
  fallback : ['pshon-platform', 'pshon_platform_dep'], default_options : ['shell=true'])
```

Add external_dep to the calling target. Compare open_external(url, SDL_OpenURL) with launch_result::accepted for SDL3. For Windows check shell_available() and call open_external(path) inside the existing deferred action. Run the standalone suite with both shell settings. Nested tests default to off.
