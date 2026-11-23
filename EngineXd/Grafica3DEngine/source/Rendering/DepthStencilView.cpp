
/**
 * @file DepthStencilView.cpp
 * @brief Implementación de la clase DepthStencilView.
 *
 * Contiene las funciones para crear, utilizar y liberar
 * la vista de profundidad y stencil de DirectX 11.
 */

#include <Rendering/DepthStencilView.h>
#include "Rendering/DeviceContext.h"
#include "Rendering/Device.h"
#include "Rendering/Texture2D.h"
#include "Engine/Prerequisitos.h"

 /**
  * @brief Inicializa la vista de profundidad y stencil.
  *
  * Comprueba que el dispositivo y la textura estén disponibles.
  * Después configura la descripción y crea la vista DSV.
  *
  * @param device Dispositivo gráfico de DirectX 11.
  * @param depthStencil Textura utilizada como buffer de profundidad.
  * @param format Formato de la vista.
  * @return HRESULT Resultado de la operación.
  */
HRESULT
DepthStencilView::init(
  Device& device,
  Texture2D& depthStencil,
  DXGI_FORMAT format)
{
  if (!device.getDevice())
  {
    ERROR("DepthStencilView", "init", "device null");
  }

  if (!depthStencil.GetTextureAddress())
  {
    ERROR("DepthStencilView", "init", "depthStencil null");
    return E_FAIL;
  }

  D3D11_DEPTH_STENCIL_VIEW_DESC descDSV;
  memset(&descDSV, 0, sizeof(descDSV));
  descDSV.Format = format;
  descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
  descDSV.Texture2D.MipSlice = 0;

  HRESULT hr = device.CreateDepthStencilView(
    depthStencil.GetTexture(),
    &descDSV,
    &m_depthStencilView
  );

  if (FAILED(hr))
  {
    ERROR("DepthStencilView", "init", "failed to create depth stencil view");
    return E_FAIL;
  }

  return S_OK;
}

/**
 * @brief Limpia el buffer de profundidad y stencil.
 *
 * Comprueba que el contexto gráfico esté inicializado
 * y limpia los valores de profundidad y stencil.
 *
 * @param deviceContext Contexto gráfico de DirectX 11.
 */
void
DepthStencilView::render(DeviceContext& deviceContext)
{
  if (!deviceContext.getDeviceContext())
  {
    ERROR("DepthStencilView", "render", "deviceContext null");
    return;
  }

  deviceContext.ClearDepthStencilView(
    m_depthStencilView,
    D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
    1.0f,
    0
  );
}

/**
 * @brief Libera la vista de profundidad y stencil.
 *
 * Libera el recurso de DirectX 11 asociado a la vista.
 */
void
DepthStencilView::destroy()
{
  SAFE_RELEASE(m_depthStencilView);
}
