#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>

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

	HRESULT Initialize(const MonitorInfo& monitor);
	void Shutdown();

	bool IsInitialized() const;

private:
	Microsoft::WRL::ComPtr<ID3D11Device> m_device;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_context;
	Microsoft::WRL::ComPtr<IDXGIOutputDuplication> m_duplication;
};
