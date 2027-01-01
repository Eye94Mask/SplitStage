#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>
#include <dxgi1_2.h>
#include <string>
#include <vector>

struct MonitorInfo {
	UINT adapterIndex = 0;
	UINT outputIndex = 0;

	std::wstring adapterName;
	std::wstring deviceName;

	HMONITOR monitorHandle = nullptr;

	RECT desktopCoordinates{};

	DXGI_MODE_ROTATION rotation = DXGI_MODE_ROTATION_UNSPECIFIED;

	bool attachedToDesktop = false;
};

class DesktopDuplicator {
public:
	static HRESULT EnumerateMonitors(std::vector<MonitorInfo>& monitors);
};