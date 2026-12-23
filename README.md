# Win-Lite (Native C 1:1 Rewrite)

Native C11 rewrite of the Win-Lite Windows desktop shell workspace (`0.4.4`, MIT), structured into cross-platform C core libraries and `_WIN32`-gated Win32/DWM/Shell executables targeting Windows 64-bit (`x64`).

## Workspace Modules
- `core`: Theme presets (`dark`, `light`, `nord`), Direct2D geometry helpers, single-instance & DWM utilities, guardian restart backoff, and popup menu state.
- `quicksearch`: Fuzzy launcher core and `QuickSearchPopupClass` Win32 entry point (`Alt+Space`).
- `rust-explorer`: Tabbed file manager core and `RustExplorerWindowClass` Win32 entry point.
- `rust-taskbar`: Taskbar enumeration, clock formatting, and `RustTaskbarWindowClass` Win32 entry point.
- `win-lite-settings`: INI serialization/parsing, theme presets, and `WinLiteSettingsClass` Win32 entry point.
- `win-lite-installer`: `WLBN` v1 bundle header CRC-32 verification and `WinLite-Setup.exe` entry point.

## GitHub Actions (Windows 64-bit)
See `.github/workflows/build-win64-c.yml` for the MSVC `x64` CMake build, `ctest`, bundle verification, portable ZIP packaging, and `SHA256SUMS.txt`.
