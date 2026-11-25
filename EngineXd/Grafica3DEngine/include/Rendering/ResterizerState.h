
#pragma once

#include "Engine/Prerequisitos.h"

class DeviceContext;
class Device;

/**
 * @class RasterizerState
 * @brief Manages the Direct3D rasterizer state.
 *
 * Controls how polygons are rendered, including fill mode,
 * face culling, and depth clipping.
 */
class RasterizerState {
public:

	/**
	 * @brief Default constructor.
	 */
	RasterizerState() = default;

	/**
	 * @brief Default destructor.
	 */
	~RasterizerState() = default;

	/**
	 * @brief Initializes the rasterizer state with default settings.
	 *
	 * @param device Reference to the graphics device.
	 * @return HRESULT indicating whether initialization succeeded.
	 */
	HRESULT init(Device& device);

	/**
	 * @brief Initializes the rasterizer state with custom settings.
	 *
	 * @param device Reference to the graphics device.
	 * @param fill Polygon fill mode.
	 * @param cull Face culling mode.
	 * @param frontCCW Defines whether front faces are counter-clockwise.
	 * @param depthClip Enables or disables depth clipping.
	 * @return HRESULT indicating whether initialization succeeded.
	 */
	HRESULT init(
		Device& device,
		D3D11_FILL_MODE fill,
		D3D11_CULL_MODE cull,
		bool frontCCW,
		bool depthClip);

	/**
	 * @brief Updates the rasterizer state.
	 */
	void update();

	/**
	 * @brief Applies the rasterizer state to the device context.
	 *
	 * @param deviceContext Reference to the device context.
	 */
	void render(DeviceContext& deviceContext);

	/**
	 * @brief Releases the rasterizer state resource.
	 */
	void destroy();

	/**
	 * @brief Retrieves the rasterizer state.
	 *
	 * @return Pointer to the rasterizer state.
	 */
	ID3D11RasterizerState* getRasterizerState() const {
		return m_rasterizerState;
	}

private:

	/**
	 * @brief Direct3D rasterizer state resource.
	 */
	ID3D11RasterizerState* m_rasterizerState = nullptr;
};
