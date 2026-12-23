#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "inst_core.h"

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, PWSTR pCmd, int nCmd) {
    (void)hInst; (void)hPrev; (void)nCmd;
    if (pCmd && wcsstr(pCmd, L"--verify-bundle") != NULL) {
        const uint8_t sample[] = "WINLITE_C_BUNDLE_V1";
        inst_bundle_header_t hdr;
        inst_build_bundle_header(&hdr, 5, sample, sizeof(sample) - 1);
        int ok = inst_verify_bundle_header(&hdr, sample, sizeof(sample) - 1);
        return ok ? 0 : 1;
    }
    MessageBoxW(NULL,
        L"WinLite-Setup (Native C, x64)\nPer-user HKCU installation mode ready.",
        L"Win-Lite Installer", MB_OK | MB_ICONINFORMATION);
    return 0;
}
#endif
