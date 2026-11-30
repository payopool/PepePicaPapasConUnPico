
/**
 * @file RasterizerState.h
 * @brief Declaración de la clase RasterizerState para administrar
 * el estado de rasterización de DirectX 11.
 */

#pragma once

#include "Engine/Prerequisitos.h"

class DeviceContext;
class Device;

/**
 * @class RasterizerState
 * @brief Administra el estado de rasterización de DirectX 11.
 *
 * Controla la forma en que se renderizan los polígonos,
 * incluyendo el modo de relleno, la eliminación de caras
 * y el recorte de profundidad.
 */
class RasterizerState {
public:

	/**
	 * @brief Constructor por defecto.
	 *
	 * Inicializa el objeto sin crear recursos de DirectX.
	 */
	RasterizerState() = default;

	/**
	 * @brief Destructor por defecto.
	 *
	 * No libera automáticamente los recursos de DirectX.
	 * Para liberar el recurso se utiliza destroy().
	 */
	~RasterizerState() = default;

	/**
	 * @brief Inicializa el estado de rasterización
	 * con la configuración predeterminada.
	 *
	 * @param device Referencia al dispositivo gráfico de DirectX 11.
	 * @return HRESULT Resultado de la operación.
	 */
	HRESULT init(Device& device);

	/**
	 * @brief Inicializa el estado de rasterización
	 * utilizando una configuración personalizada.
	 *
	 * Permite definir el modo de relleno, el descarte de caras,
	 * la orientación de las caras frontales y el recorte de profundidad.
	 *
	 * @param device Referencia al dispositivo gráfico de DirectX 11.
	 * @param fill Modo de relleno de los polígonos.
	 * @param cull Modo de descarte de caras.
	 * @param frontCCW Indica si las caras frontales
	 * se consideran en sentido contrario a las agujas del reloj.
	 * @param depthClip Activa o desactiva el recorte de profundidad.
	 *
	 * @return HRESULT Resultado de la operación.
	 */
	HRESULT init(
		Device& device,
		D3D11_FILL_MODE fill,
		D3D11_CULL_MODE cull,
		bool frontCCW,
		bool depthClip);

	/**
	 * @brief Actualiza el estado de rasterización.
	 *
	 * Se utiliza para realizar las operaciones de actualización
	 * necesarias antes de aplicar el estado al renderizado.
	 */
	void update();

	/**
	 * @brief Aplica el estado de rasterización al contexto gráfico.
	 *
	 * @param deviceContext Referencia al contexto gráfico de DirectX 11.
	 */
	void render(DeviceContext& deviceContext);

	/**
	 * @brief Libera el recurso del estado de rasterización.
	 *
	 * Destruye la interfaz asociada al estado de rasterización
	 * y libera los recursos utilizados.
	 */
	void destroy();

	/**
	 * @brief Obtiene el puntero al estado de rasterización.
	 *
	 * @return Puntero a la interfaz ID3D11RasterizerState.
	 */
	ID3D11RasterizerState* getRasterizerState() const {
		return m_rasterizerState;
	}

private:

	/**
	 * @brief Puntero al recurso del estado de rasterización.
	 *
	 * Almacena la interfaz de DirectX 11 que controla
	 * la configuración de rasterización.
	 */
	ID3D11RasterizerState* m_rasterizerState = nullptr;
};
