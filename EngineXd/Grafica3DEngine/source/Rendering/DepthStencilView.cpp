
/**
 * @file DepthStencilView.cpp
 * @brief Implementación de la clase DepthStencilView para crear,
 * utilizar y liberar la vista del buffer de profundidad y stencil.
 *
 * Contiene los métodos necesarios para inicializar la vista,
 * limpiar el buffer durante el renderizado y liberar sus recursos.
 */

#include "Rendering/DepthStencilView.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"
#include "Rendering/Texture2D.h"

 /**
  * @brief Inicializa la vista de profundidad y stencil.
  *
  * Comprueba que el dispositivo y la textura estén disponibles.
  * Después configura la descripción de la vista y solicita
  * al dispositivo de DirectX 11 su creación.
  *
  * @param device Referencia al dispositivo gráfico de DirectX 11.
  * @param depthStencil Textura utilizada como buffer de profundidad.
  * @param format Formato de la vista de profundidad y stencil.
  *
  * @return HRESULT Resultado de la operación.
  * @retval S_OK Si la vista se creó correctamente.
  * @retval E_FAIL Si la textura no está disponible.
  */
HRESULT
DepthStencilView::init(Device& device, Texture2D& depthStencil, DXGI_FORMAT format) {
  if (!device.getDevice()) {
    ERROR("DepthStencilView", "init", "Device is null.");
  }

  if (!depthStencil.GetTextureAddress()) {
    ERROR("DepthStencilView", "init", "Texture is null.");
    return E_FAIL;
  }

  // Configura la descripción de la vista de profundidad y stencil.
  D3D11_DEPTH_STENCIL_VIEW_DESC descDSV;
  memset(&descDSV, 0, sizeof(descDSV));
  descDSV.Format = format;
  descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS;
  descDSV.Texture2D.MipSlice = 0;

  // Crea la vista de profundidad y stencil.
  HRESULT hr = device.CreateDepthStencilView(depthStencil.GetTexture(),
    &descDSV,
    &m_DepthStencilView);

  if (FAILED(hr)) {
    ERROR("DepthStencilView", "init",
      ("Failed to create depth stencil view. HRESULT: " + std::to_string(hr)).c_str());
    return hr;
  }

  return S_OK;
}

/**
 * @brief Inicializa la vista de profundidad y stencil
 * especificando la dimensión del recurso.
 *
 * Comprueba que el dispositivo y la textura estén disponibles.
 * Configura la descripción de la vista según el formato y la
 * dimensión indicados, y posteriormente crea el recurso.
 *
 * @param device Referencia al dispositivo gráfico de DirectX 11.
 * @param depthStencil Textura utilizada como buffer de profundidad.
 * @param Format Formato de la vista de profundidad y stencil.
 * @param ViewDimension Dimensión de la vista que se desea crear.
 *
 * @return HRESULT Resultado de la operación.
 * @retval S_OK Si la vista se creó correctamente.
 * @retval E_POINTER Si el dispositivo no está inicializado.
 * @retval E_FAIL Si la textura no está disponible.
 */
HRESULT
DepthStencilView::init(Device& device,
  Texture2D& depthStencil,
  DXGI_FORMAT Format,
  D3D11_DSV_DIMENSION ViewDimension) {
  if (!device.getDevice()) {
    ERROR("DepthStencilView", "init", "Device is null.");
    return E_POINTER;
  }

  if (!depthStencil.GetTextureAddress()) {
    ERROR("DepthStencilView", "init", "Texture is null.");
    return E_FAIL;
  }

  D3D11_DEPTH_STENCIL_VIEW_DESC descDSV{};
  descDSV.Format = Format;
  descDSV.ViewDimension = ViewDimension;

  if (ViewDimension == D3D11_DSV_DIMENSION_TEXTURE2D) {
    descDSV.Texture2D.MipSlice = 0;
  }

  HRESULT hr = device.CreateDepthStencilView(depthStencil.GetTexture(),
    &descDSV,
    &m_DepthStencilView);

  if (FAILED(hr)) {
    ERROR("DepthStencilView", "init",
      ("Failed to create depth stencil view. HRESULT: " + std::to_string(hr)).c_str());
    return hr;
  }

  return S_OK;
}

/**
 * @brief Aplica la limpieza del buffer de profundidad y stencil.
 *
 * Comprueba que el contexto gráfico esté inicializado y limpia
 * los valores almacenados en la vista de profundidad y stencil.
 *
 * @param deviceContext Referencia al contexto gráfico de DirectX 11.
 *
 * @note La profundidad se restablece a 1.0 y el valor de stencil a 0.
 */
void
DepthStencilView::render(DeviceContext& deviceContext) {
  if (!deviceContext.getDeviceContext()) {
    ERROR("DepthStencilView", "render", "Device context is null.");
    return;
  }

  // Limpia los valores del buffer de profundidad y stencil.
  deviceContext.ClearDepthStencilView(m_DepthStencilView,
    D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
    1.0f,
    0);
}

/**
 * @brief Libera la vista de profundidad y stencil.
 *
 * Utiliza SAFE_RELEASE para liberar la interfaz de DirectX 11
 * y establecer el puntero en nullptr.
 */
void
DepthStencilView::destroy() {
  SAFE_RELEASE(m_DepthStencilView);
}
