#include "DesktopDuplicator.h"

#include <iostream>
#include <iomanip>
#include <vector>

const wchar_t* GetRotationName(DXGI_MODE_ROTATION rotation) {
    switch (rotation) {
        case DXGI_MODE_ROTATION_IDENTITY:  return L"Identity";

        case DXGI_MODE_ROTATION_ROTATE90:  return L"Rotate90";

        case DXGI_MODE_ROTATION_ROTATE180: return L"Rotate180";

        case DXGI_MODE_ROTATION_ROTATE270: return L"Rotate270";

        default: return L"Unspecified";
    }
}

int main() {
    std::vector<MonitorInfo> monitors;

    HRESULT hr = DesktopDuplicator::EnumerateMonitors(monitors);

    if (FAILED(hr)) {
        std::wcerr
            << L"Failed to enumerate monitors. HRESULT: 0x"
            << std::hex
            << static_cast<unsigned long>(hr)
            << std::dec
            << std::endl;

        return 1;
    }
    
    if (monitors.empty()) {
        std::wcerr << L"No monitors detected." << std::endl;
        return 1;
    }

    DesktopDuplicator duplicator;

    hr = duplicator.Initialize(monitors[0]);

    if (FAILED(hr)) {
        std::wcerr
            << L"Failed to initialize Desktop Duplication. HRESULT: 0x"
            << std::hex
            << static_cast<unsigned long>(hr)
            << std::dec
            << std::endl;

        return 1;
    }

    std::wcout
        << L"SplitStage - Monitor Enumeration"
        << std::endl;

    std::wcout
        << L"Detected monitors: "
        << monitors.size()
        << std::endl
        << std::endl;

    for (size_t i = 0; i < monitors.size(); ++i) {
        const auto& monitor = monitors[i];

        const RECT& rect = monitor.desktopCoordinates;

        const LONG width = rect.right - rect.left;
        const LONG height = rect.bottom - rect.top;

        std::wcout
            << L"[" << i << L"] "
            << monitor.deviceName
            << std::endl;

        std::wcout
            << L"  Adapter : "
            << monitor.adapterName
            << std::endl;

        std::wcout
            << L"  Adapter Index : "
            << monitor.adapterIndex
            << std::endl;

        std::wcout
            << L"  Output Index : "
            << monitor.outputIndex
            << std::endl;
        
        std::wcout
            << L"  Resolution : "
            << width << L" x " << height
            << std::endl;

        std::wcout
            << L"  Position: ("
            << rect.left << L", "
            << rect.top << L")"
            << std::endl;
        std::wcout
            << L"  Rotation : "
            << GetRotationName(monitor.rotation)
            << std::endl;

        std::wcout
            << L"  Attached : "
            << (monitor.attachedToDesktop ? L"Yes" : L"No")
            << std::endl;

        std::wcout << std::endl;
    }

    return 0;
}