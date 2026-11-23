
/**
 * @file DepthStencilView.h
 * @brief Declaración de la clase DepthStencilView.
 *
 * Administra la vista de profundidad y stencil utilizada
 * durante el renderizado de DirectX 11.
 */

#pragma once
#include "Engine/Prerequisitos.h"

class DeviceContext;
class Device;
class Texture2D;

/**
 * @class DepthStencilView
 * @brief Gestiona la vista de profundidad y stencil.
 *
 * Permite inicializar, utilizar y liberar el recurso
 * de profundidad y stencil de DirectX 11.
 */
class DepthStencilView {
public:

  /**
   * @brief Constructor por defecto.
   */
  DepthStencilView() = default;

  /**
   * @brief Destructor por defecto.
   */
  ~DepthStencilView() = default;

  /**
   * @brief Inicializa la vista de profundidad y stencil.
   *
   * @param device Dispositivo gráfico de DirectX 11.
   * @param depthStencil Textura que contiene el buffer de profundidad.
   * @param format Formato de la vista.
   * @return HRESULT Resultado de la inicialización.
   */
  HRESULT init(
    Device& device,
    Texture2D& depthStencil,
    DXGI_FORMAT format
  );

  /**
   * @brief Inicializa la vista con una dimensión específica.
   *
   * @param device Dispositivo gráfico de DirectX 11.
   * @param depthStencil Textura de profundidad.
   * @param format Formato de la vista.
   * @param ViewDimension Dimensión de la vista DSV.
   * @return HRESULT Resultado de la inicialización.
   */
  HRESULT init(
    Device& device,
    Texture2D& depthStencil,
    DXGI_FORMAT format,
    D3D11_DSV_DIMENSION ViewDimension
  );

  /**
   * @brief Actualiza el estado de la vista.
   */
  void update() {};

  /**
   * @brief Limpia el buffer de profundidad y stencil.
   *
   * @param devicecontext Contexto gráfico de DirectX 11.
   */
  void render(DeviceContext& devicecontext);

  /**
   * @brief Libera los recursos de la vista.
   */
  void destroy();

  /**
   * @brief Obtiene la vista de profundidad y stencil.
   *
   * @return ID3D11DepthStencilView* Puntero al recurso.
   */
  ID3D11DepthStencilView* getDepthStencilView() const {
    return m_depthStencilView;
  }

private:

  /** @brief Recurso de vista de profundidad y stencil. */
  ID3D11DepthStencilView* m_depthStencilView = nullptr;
};
