
/**
 * @file RenderTargetView.cpp
 * @brief Implementación de la clase RenderTargetView para administrar
 * la vista de destino de renderizado de DirectX 11.
 *
 * Contiene los métodos para crear, configurar, utilizar y liberar
 * la vista donde se dibuja la escena gráfica.
 */

#include "Rendering/RenderTargetView.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"
#include "Rendering/DepthStencilView.h"
#include "Rendering/Texture2D.h"

 /**
  * @brief Inicializa la vista de destino de renderizado.
  *
  * Comprueba que el dispositivo, el buffer de intercambio y el formato
  * sean válidos. Después configura la descripción de la vista y solicita
  * su creación al dispositivo de DirectX 11.
  *
  * @param device Referencia al dispositivo gráfico de DirectX 11.
  * @param backBuffer Textura que contiene el buffer de intercambio.
  * @param Format Formato de la vista de destino de renderizado.
  *
  * @return HRESULT Resultado de la operación.
  * @retval S_OK Si la vista se creó correctamente.
  * @retval E_POINTER Si el dispositivo o la textura no están disponibles.
  * @retval E_INVALIDARG Si el formato especificado no es válido.
  */
HRESULT
RenderTargetView::init(Device& device, Texture2D& backBuffer, DXGI_FORMAT Format) {
  if (!device.getDevice()) {
    ERROR("RenderTargetView", "init", "Device is nullptr.");
    return E_POINTER;
  }

  if (!backBuffer.GetTextureAddress()) {
    ERROR("RenderTargetView", "init", "Texture is nullptr.");
    return E_POINTER;
  }

  if (Format == DXGI_FORMAT_UNKNOWN) {
    ERROR("RenderTargetView", "init", "Format is DXGI_FORMAT_UNKNOWN.");
    return E_INVALIDARG;
  }

  // Configura la descripción de la vista de destino de renderizado.
  D3D11_RENDER_TARGET_VIEW_DESC desc;
  memset(&desc, 0, sizeof(desc));
  desc.Format = Format;
  desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;

  // Crea la vista de destino de renderizado.
  HRESULT hr = device.CreateRenderTargetView(backBuffer.GetTexture(),
    &desc,
    &m_renderTargetView);

  if (FAILED(hr)) {
    ERROR("RenderTargetView", "init",
      ("Failed to create render target view. HRESULT: " + std::to_string(hr)).c_str());
    return hr;
  }
  return S_OK;
}

/**
 * @brief Inicializa la vista de destino de renderizado
 * utilizando una dimensión específica.
 *
 * Comprueba que el dispositivo, la textura y el formato sean válidos.
 * Configura la descripción de la vista con la dimensión indicada
 * y solicita su creación al dispositivo gráfico.
 *
 * @param device Referencia al dispositivo gráfico de DirectX 11.
 * @param inTex Textura que se utilizará como destino de renderizado.
 * @param ViewDimension Dimensión de la vista de destino.
 * @param Format Formato de la vista de destino de renderizado.
 *
 * @return HRESULT Resultado de la operación.
 * @retval S_OK Si la vista se creó correctamente.
 * @retval E_POINTER Si el dispositivo o la textura no están disponibles.
 * @retval E_INVALIDARG Si el formato especificado no es válido.
 */
HRESULT
RenderTargetView::init(Device& device,
  Texture2D& inTex,
  D3D11_RTV_DIMENSION ViewDimension,
  DXGI_FORMAT Format) {
  if (!device.getDevice()) {
    ERROR("RenderTargetView", "init", "Device is nullptr.");
    return E_POINTER;
  }

  if (!inTex.GetTextureAddress()) {
    ERROR("RenderTargetView", "init", "Texture is nullptr.");
    return E_POINTER;
  }

  if (Format == DXGI_FORMAT_UNKNOWN) {
    ERROR("RenderTargetView", "init", "Format is DXGI_FORMAT_UNKNOWN.");
    return E_INVALIDARG;
  }

  // Configura la descripción de la vista de destino de renderizado.
  D3D11_RENDER_TARGET_VIEW_DESC desc;
  memset(&desc, 0, sizeof(desc));
  desc.Format = Format;
  desc.ViewDimension = ViewDimension;

  // Crea la vista de destino de renderizado.
  HRESULT hr = device.CreateRenderTargetView(inTex.m_texture,
    &desc,
    &m_renderTargetView);

  if (FAILED(hr)) {
    ERROR("RenderTargetView", "init",
      ("Failed to create render target view. HRESULT: " + std::to_string(hr)).c_str());
    return hr;
  }

  return S_OK;
}

/**
 * @brief Utiliza la vista de destino de renderizado junto
 * con la vista de profundidad y stencil.
 *
 * Comprueba que el contexto y la vista de destino estén disponibles.
 * Limpia el destino de renderizado con el color indicado y configura
 * ambas vistas en el pipeline de DirectX 11.
 *
 * @param deviceContext Referencia al contexto gráfico de DirectX 11.
 * @param depthStencilView Vista utilizada para las operaciones de profundidad y stencil.
 * @param numViews Cantidad de vistas de destino que se van a configurar.
 * @param ClearColor Arreglo con los componentes de color RGBA para limpiar el destino.
 */
void
RenderTargetView::render(DeviceContext& deviceContext,
  DepthStencilView& depthStencilView,
  unsigned int numViews,
  const float ClearColor[4]) {
  if (!deviceContext.getDeviceContext()) {
    ERROR("RenderTargetView", "render", "DeviceContext is nullptr.");
    return;
  }

  if (!m_renderTargetView) {
    ERROR("RenderTargetView", "render", "RenderTargetView is nullptr.");
    return;
  }

  // Limpia la vista de destino de renderizado con el color especificado.
  deviceContext.ClearRenderTargetView(m_renderTargetView, ClearColor);

  // Configura las vistas de destino de renderizado y de profundidad.
  deviceContext.OMSetRenderTargets(numViews,
    &m_renderTargetView,
    depthStencilView.getDepthStencilView());
}

/**
 * @brief Utiliza la vista de destino de renderizado sin una vista
 * de profundidad y stencil.
 *
 * Comprueba que el contexto y la vista de destino estén disponibles.
 * Después configura la vista en el pipeline de DirectX 11.
 *
 * @param deviceContext Referencia al contexto gráfico de DirectX 11.
 * @param numViews Cantidad de vistas de destino que se van a configurar.
 */
void
RenderTargetView::render(DeviceContext& deviceContext, unsigned int numViews) {
  if (!deviceContext.getDeviceContext()) {
    ERROR("RenderTargetView", "render", "DeviceContext is nullptr.");
    return;
  }
  if (!m_renderTargetView) {
    ERROR("RenderTargetView", "render", "RenderTargetView is nullptr.");
    return;
  }

  // Configura la vista de destino de renderizado sin una vista de profundidad.
  deviceContext.OMSetRenderTargets(numViews, &m_renderTargetView, nullptr);
}

/**
 * @brief Libera la vista de destino de renderizado.
 *
 * Utiliza SAFE_RELEASE para liberar la interfaz de DirectX 11
 * y establecer el puntero en nullptr.
 */
void
RenderTargetView::destroy() {
  SAFE_RELEASE(m_renderTargetView);
}
