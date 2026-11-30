
#include "Rendering/ResterizerState.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"

/**
 * @brief Inicializa el estado de rasterización con una configuración predeterminada.
 *
 * Configura el renderizado de polígonos sólidos, la eliminación de caras
 * traseras y la limitación de profundidad.
 *
 * @param device Referencia al dispositivo gráfico.
 * @return HRESULT que indica si la inicialización se realizó correctamente.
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
 * @brief Inicializa el estado de rasterización con una configuración personalizada.
 *
 * Permite especificar el modo de relleno, el tipo de eliminación de caras,
 * la orientación de las caras frontales y la limitación de profundidad.
 *
 * @param device Referencia al dispositivo gráfico.
 * @param fill Modo de relleno de los polígonos.
 * @param cull Modo de eliminación de caras.
 * @param frontCCW Indica si las caras frontales tienen orientación antihoraria.
 * @param depthClip Activa o desactiva la limitación de profundidad.
 * @return HRESULT que indica si la inicialización se realizó correctamente.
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
 * @brief Actualiza el estado de rasterización.
 *
 * Actualmente, esta función no realiza ninguna operación.
 */
void RasterizerState::update() {}

/**
 * @brief Aplica el estado de rasterización al contexto del dispositivo.
 *
 * Comprueba que el estado de rasterización esté inicializado antes
 * de aplicarlo al contexto gráfico.
 *
 * @param deviceContext Referencia al contexto del dispositivo.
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
 * @brief Libera el recurso del estado de rasterización.
 *
 * Utiliza SAFE_RELEASE para liberar la memoria y establecer
 * el puntero del recurso en nullptr.
 */
void RasterizerState::destroy() {
	SAFE_RELEASE(m_rasterizerState);
}
