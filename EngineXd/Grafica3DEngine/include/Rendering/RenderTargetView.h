
/**
 * @file RenderTargetView.h
 * @brief Declaración de la clase RenderTargetView.
 *
 * Administra las vistas de renderizado utilizadas por DirectX 11
 * para mostrar contenido gráfico en pantalla o en texturas.
 */

#pragma once
#include "Engine/Prerequisitos.h"

class DeviceContext;
class Device;
class Texture2D;
class DepthStencilView;

/**
 * @class RenderTargetView
 * @brief Gestiona las vistas de renderizado de DirectX 11.
 *
 * Permite crear, configurar, utilizar y liberar vistas
 * de renderizado asociadas a texturas.
 */
class RenderTargetView {
public:

  /**
   * @brief Constructor por defecto.
   */
  RenderTargetView() = default;

  /**
   * @brief Destructor por defecto.
   */
  ~RenderTargetView() = default;

  /**
   * @brief Inicializa una vista de renderizado.
   *
   * Crea una vista a partir de una textura y un formato especificado.
   *
   * @param device Dispositivo gráfico de DirectX 11.
   * @param backBuffer Textura que se utilizará como render target.
   * @param Format Formato de la vista de renderizado.
   * @return HRESULT Resultado de la inicialización.
   */
  HRESULT init(
    Device& device,
    Texture2D& backBuffer,
    DXGI_FORMAT Format
  );

  /**
   * @brief Inicializa una vista de renderizado con dimensión específica.
   *
   * Permite configurar la dimensión de la vista antes de crearla.
   *
   * @param device Dispositivo gráfico de DirectX 11.
   * @param inTex Textura que se utilizará como render target.
   * @param ViewDimension Dimensión de la vista.
   * @param Format Formato de la vista.
   * @return HRESULT Resultado de la inicialización.
   */
  HRESULT init(
    Device& device,
    Texture2D& inTex,
    D3D11_RTV_DIMENSION ViewDimension,
    DXGI_FORMAT Format
  );

  /**
   * @brief Actualiza el estado de la vista.
   */
  void update();

  /**
   * @brief Limpia y configura el render target.
   *
   * Limpia la vista de renderizado y la enlaza con la vista
   * de profundidad y stencil.
   *
   * @param deviceContext Contexto gráfico de DirectX 11.
   * @param depthStencilView Vista de profundidad y stencil.
   * @param numViews Cantidad de vistas de renderizado.
   * @param ClearColor Color utilizado para limpiar el render target.
   */
  void render(
    DeviceContext& deviceContext,
    DepthStencilView& depthStencilView,
    unsigned int numViews,
    const float ClearColor[4]
  );

  /**
   * @brief Configura el render target sin vista de profundidad.
   *
   * @param deviceContext Contexto gráfico de DirectX 11.
   * @param numViews Cantidad de vistas de renderizado.
   */
  void render(
    DeviceContext& deviceContext,
    unsigned int numViews
  );

  /**
   * @brief Libera los recursos de la vista de renderizado.
   */
  void destroy();

  /**
   * @brief Obtiene la vista de renderizado.
   *
   * @return ID3D11RenderTargetView* Puntero a la vista.
   */
  ID3D11RenderTargetView* getRenderTargetView() const {
    return m_renderTargetView;
  }

private:

  /**
   * @brief Recurso de vista de renderizado.
   */
  ID3D11RenderTargetView* m_renderTargetView = nullptr;
};
