#include "DesktopDuplicator.h"
#include <wrl/client.h>

#pragma comment(lib, "dxgi.lib")

using Microsoft::WRL::ComPtr;

HRESULT DesktopDuplicator::EnumerateMonitors(std::vector<MonitorInfo>& monitors) {
	monitors.clear();

	ComPtr<IDXGIFactory1> factory;

	HRESULT hr = CreateDXGIFactory1(IID_PPV_ARGS(factory.GetAddressOf()));

	if (FAILED(hr)) { return hr; }

	// List GPU adapters
	for (UINT adapterIndex = 0; ; ++adapterIndex) {
		ComPtr<IDXGIAdapter1> adapter;

		hr = factory->EnumAdapters1(adapterIndex, adapter.GetAddressOf());

		if (hr == DXGI_ERROR_NOT_FOUND) { break; }

		if (FAILED(hr)) { return hr; }

		DXGI_ADAPTER_DESC1 adapterDesc{};
		hr = adapter->GetDesc1(&adapterDesc);

		if (FAILED(hr)) { return hr; }

		// List the outputs connected to the adapter
		for (UINT outputIndex = 0; ; ++outputIndex) {
			ComPtr<IDXGIOutput> output;
			
			hr = adapter->EnumOutputs(outputIndex, output.GetAddressOf());

			if (hr == DXGI_ERROR_NOT_FOUND) { break; }

			if (FAILED(hr)) { return hr; }

			DXGI_OUTPUT_DESC outputDesc{};
			hr = output->GetDesc(&outputDesc);

			if (FAILED(hr)) { return hr; }

			MonitorInfo info;

			info.adapterIndex = adapterIndex;
			info.outputIndex = outputIndex;
			info.adapterName = adapterDesc.Description;
			info.deviceName = outputDesc.DeviceName;

			info.monitorHandle = outputDesc.Monitor;
			info.desktopCoordinates = outputDesc.DesktopCoordinates;

			info.rotation = outputDesc.Rotation;
			info.attachedToDesktop = outputDesc.AttachedToDesktop != FALSE;

			monitors.push_back(std::move(info));
		}
	}

	return S_OK;
}