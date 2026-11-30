
/**
 * @file DepthStencilView.h
 * @brief Declaración de la clase DepthStencilView para administrar
 * la vista del buffer de profundidad y stencil en DirectX 11.
 */

#pragma once
#include "Engine/Prerequisitos.h"

class Device;
class DeviceContext;
class Texture2D;

/**
 * @class DepthStencilView
 * @brief Administra la vista de profundidad y stencil utilizada
 * en el pipeline de renderizado de DirectX 11.
 *
 * Permite inicializar, actualizar, utilizar y liberar la vista
 * asociada a un buffer de profundidad.
 */
class
  DepthStencilView {
public:
  /**
   * @brief Constructor por defecto.
   *
   * Inicializa el objeto sin crear recursos de DirectX.
   */
  DepthStencilView() = default;

  /**
   * @brief Destructor por defecto.
   *
   * No libera automáticamente los recursos de DirectX.
   * Para liberar los recursos se utiliza destroy().
   */
  ~DepthStencilView() = default;

  /**
   * @brief Inicializa la vista de profundidad y stencil.
   *
   * Crea una DepthStencilView utilizando el dispositivo,
   * la textura del buffer de profundidad y el formato especificado.
   *
   * @param device Dispositivo de DirectX 11 utilizado para crear el recurso.
   * @param depthStencil Textura que contiene el buffer de profundidad.
   * @param Format Formato utilizado para la vista de profundidad y stencil.
   *
   * @return HRESULT Resultado de la operación.
   */
  HRESULT
    init(Device& device, Texture2D& depthStencil, DXGI_FORMAT Format);

  /**
   * @brief Inicializa la vista de profundidad y stencil
   * especificando su dimensión.
   *
   * Permite definir la dimensión de la vista que se utilizará
   * al crear el recurso.
   *
   * @param device Dispositivo de DirectX 11 utilizado para crear el recurso.
   * @param depthStencil Textura que contiene el buffer de profundidad.
   * @param Format Formato utilizado para la vista de profundidad y stencil.
   * @param ViewDimension Dimensión de la vista de profundidad y stencil.
   *
   * @return HRESULT Resultado de la operación.
   */
  HRESULT
    init(Device& device,
      Texture2D& depthStencil,
      DXGI_FORMAT Format,
      D3D11_DSV_DIMENSION ViewDimension);

  /**
   * @brief Actualiza la vista de profundidad y stencil.
   *
   * Se utiliza para realizar las operaciones de actualización
   * necesarias antes del renderizado.
   */
  void
    update();

  /**
   * @brief Utiliza la vista de profundidad y stencil
   * en el contexto gráfico.
   *
   * @param deviceContext Contexto de DirectX 11 utilizado para renderizar.
   */
  void
    render(DeviceContext& deviceContext);

  /**
   * @brief Libera la vista de profundidad y stencil.
   *
   * Destruye el recurso asociado y libera la interfaz de DirectX.
   */
  void
    destroy();

  /**
   * @brief Obtiene el puntero a la interfaz de la vista de profundidad.
   *
   * @return Puntero a la interfaz ID3D11DepthStencilView.
   */
  ID3D11DepthStencilView* getDepthStencilView() const
  {
    return m_DepthStencilView;
  }

  /**
   * @brief Obtiene la dirección del puntero de la vista de profundidad.
   *
   * Permite acceder a la dirección del puntero para operaciones
   * que requieren modificar o asignar el recurso.
   *
   * @return Dirección del puntero ID3D11DepthStencilView.
   */
  ID3D11DepthStencilView** getAddressOfDepthStencilView()
  {
    return &m_DepthStencilView;
  }

private:
  /**
   * @brief Puntero a la interfaz de la vista de profundidad y stencil.
   *
   * Almacena el recurso de DirectX 11 utilizado para gestionar
   * el buffer de profundidad durante el renderizado.
   */
  ID3D11DepthStencilView* m_DepthStencilView = nullptr;
};
