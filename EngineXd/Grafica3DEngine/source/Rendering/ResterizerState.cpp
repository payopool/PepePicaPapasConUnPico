
#include "Rendering/ResterizerState.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"

/**
 * @brief Initializes the rasterizer state with default configuration.
 *
 * Configures solid polygon rendering, back-face culling,
 * and depth clipping.
 *
 * @param device Reference to the graphics device.
 * @return HRESULT indicating whether initialization succeeded.
 */
HRESULT RasterizerState::init(Device& device) {
	D3D11_RASTERIZER_DESC rasterizerDesc = {};

	rasterizerDesc.FillMode = D3D11_FILL_SOLID;
	rasterizerDesc.CullMode = D3D11_CULL_BACK;
	rasterizerDesc.FrontCounterClockwise = FALSE;
	rasterizerDesc.DepthBias = 0;
	rasterizerDesc.DepthBiasClamp = 0.0f;
	rasterizerDesc.SlopeScaledDepthBias = 0.0f;
	rasterizerDesc.DepthClipEnable = TRUE;
	rasterizerDesc.ScissorEnable = FALSE;
	rasterizerDesc.MultisampleEnable = FALSE;
	rasterizerDesc.AntialiasedLineEnable = FALSE;

	HRESULT hr = device.CreateRasterizerState(
		&rasterizerDesc,
		&m_rasterizerState);

	if (FAILED(hr)) {
		ERROR("RasterizerState", "init",
			("Failed to create rasterizer state. HRESULT: " +
				std::to_string(hr)).c_str());
		return hr;
	}

	return S_OK;
}

/**
 * @brief Initializes the rasterizer state using custom settings.
 *
 * Allows the user to specify the fill mode, culling mode,
 * front-face orientation, and depth clipping.
 *
 * @param device Reference to the graphics device.
 * @param fill Polygon fill mode.
 * @param cull Face culling mode.
 * @param frontCCW Defines whether front faces are counter-clockwise.
 * @param depthClip Enables or disables depth clipping.
 * @return HRESULT indicating whether initialization succeeded.
 */
HRESULT RasterizerState::init(
	Device& device,
	D3D11_FILL_MODE fill,
	D3D11_CULL_MODE cull,
	bool frontCCW,
	bool depthClip) {

	D3D11_RASTERIZER_DESC desc{};

	desc.FillMode = fill;
	desc.CullMode = cull;
	desc.FrontCounterClockwise = frontCCW;
	desc.DepthClipEnable = depthClip;

	HRESULT hr = device.CreateRasterizerState(
		&desc,
		&m_rasterizerState);

	if (FAILED(hr)) {
		ERROR("RasterizerState", "init",
			("Failed to create rasterizer state. HRESULT: " +
				std::to_string(hr)).c_str());
		return hr;
	}

	return S_OK;
}

/**
 * @brief Updates the rasterizer state.
 *
 * Currently, this function does not perform any operations.
 */
void RasterizerState::update() {}

/**
 * @brief Applies the rasterizer state to the device context.
 *
 * @param deviceContext Reference to the device context.
 */
void RasterizerState::render(DeviceContext& deviceContext) {

	if (!m_rasterizerState) {
		ERROR("RasterizerState", "render",
			"Rasterizer state is not initialized.");
		return;
	}

	deviceContext.RSSetState(m_rasterizerState);
}

/**
 * @brief Releases the rasterizer state resource.
 */
void RasterizerState::destroy() {
	SAFE_RELEASE(m_rasterizerState);
}
