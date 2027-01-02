#include "DesktopDuplicator.h"

#include <d3d11.h>
#include <d3d11_2.h>
#include <wrl/client.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

using Microsoft::WRL::ComPtr;

HRESULT DesktopDuplicator::Initialize(const MonitorInfo& monitor) {
	Shutdown();

	ComPtr<IDXGIFactory1> factory;

	HRESULT hr = CreateDXGIFactory1(IID_PPV_ARGS(factory.GetAddressOf()));

	if (FAILED(hr)) { return hr; }

	ComPtr<IDXGIAdapter1> adapter;

	hr = factory->EnumAdapters1(monitor.adapterIndex, adapter.GetAddressOf());

	if (FAILED(hr)) { return hr; }

	// Create a D3D11 device on the specified GPU adapter
	D3D_FEATURE_LEVEL featureLevel{};

	const D3D_FEATURE_LEVEL featureLevels[] = {
		D3D_FEATURE_LEVEL_11_1,
		D3D_FEATURE_LEVEL_11_0
	};

	hr = D3D11CreateDevice(
		adapter.Get(),
		D3D_DRIVER_TYPE_UNKNOWN,
		nullptr,
		D3D11_CREATE_DEVICE_BGRA_SUPPORT,
		featureLevels,
		ARRAYSIZE(featureLevels),
		D3D11_SDK_VERSION,
		m_device.GetAddressOf(),
		&featureLevel,
		m_context.GetAddressOf()
	);

	if (FAILED(hr)) {
		Shutdown();
		return hr;
	}

	// Get the output from the target monitor
	ComPtr<IDXGIOutput> output;

	hr = adapter->EnumOutputs(
		monitor.outputIndex,
		output.GetAddressOf()
	);

	if (FAILED(hr)) {
		Shutdown();
		return hr;
	}

	ComPtr<IDXGIOutput1> output1;

	hr = output.As(&output1);

	if (FAILED(hr)) {
		Shutdown();
		return hr;
	}

	// Start Desktop Duplication
	hr = output1->DuplicateOutput(m_device.Get(), m_duplication.GetAddressOf());

	if (FAILED(hr)) {
		Shutdown();
		return hr;
	}

	return S_OK;
}

void DesktopDuplicator::Shutdown() {
	m_duplication.Reset();
	m_context.Reset();
	m_device.Reset();
}

bool DesktopDuplicator::IsInitialized() const {
	return m_duplication != nullptr;
}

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