
/**
 * @file Texture2D.cpp
 * @brief Implementación de la clase Texture2D para administrar texturas 2D.
 *
 * Contiene las funciones para inicializar, renderizar y liberar
 * los recursos de una textura utilizada por DirectX 11.
 *
 * @author
 * @date
 */

#include "Rendering/Texture2D.h"
#include "Rendering/Device.h"
#include "Rendering/DeviceContext.h"

 /**
  * @brief Destructor de la clase Texture2D.
  *
  * Libera los recursos asociados a la textura antes de destruir el objeto.
  */
Texture2D::~Texture2D() noexcept
{
  destroy();
}

/**
 * @brief Inicializa una textura a partir de un archivo de imagen.
 *
 * Comprueba que el dispositivo esté inicializado y que el nombre
 * de la textura sea válido. Después determina la extensión del archivo
 * para iniciar su carga.
 *
 * @param device Referencia al dispositivo gráfico de DirectX 11.
 * @param textureName Nombre y ruta de la textura sin extensión.
 * @param extencionType Tipo de extensión de la imagen.
 *
 * @return HRESULT Resultado de la operación.
 * @retval S_OK Si la inicialización se realiza correctamente.
 * @retval E_POINTER Si el dispositivo no está inicializado.
 * @retval E_INVALIDARG Si el nombre o la extensión no son válidos.
 * @retval E_NOTIMPL Si la carga del formato no está implementada.
 */
HRESULT
Texture2D::init(
  Device& device,
  const std::string& textureName,
  ExtensionType extencionType)
{
  if (!device.getDevice())
  {
    ERROR("Texture2D", "init", "Device is not initialized.");
    return E_POINTER;
  }

  if (textureName.empty())
  {
    ERROR("Texture2D", "init", "Texture name is empty.");
    return E_INVALIDARG;
  }

  HRESULT hr = S_OK;

  switch (extencionType)
  {
  case DDS:
    ERROR("Texture2D", "init", "DDS loading is not implemented.");
    return E_NOTIMPL;

  case PNG:
    m_textureName = textureName + ".png";
    hr = InitTextureFromImage(device, m_textureName, *this);
    break;

  case JPG:
    m_textureName = textureName + ".jpg";
    hr = InitTextureFromImage(device, m_textureName, *this);
    break;

  default:
    ERROR("Texture2D", "init", "Unsupported extension type.");
    return E_INVALIDARG;
  }

  return hr;
}

/**
 * @brief Inicializa una textura en memoria.
 *
 * Crea una textura de DirectX 11 utilizando las dimensiones,
 * el formato y las banderas de enlace especificadas.
 *
 * @param device Referencia al dispositivo gráfico.
 * @param width Ancho de la textura.
 * @param height Alto de la textura.
 * @param Format Formato de la textura.
 * @param BindFlags Banderas de enlace.
 * @param sampleCount Cantidad de muestras.
 * @param qualityLevels Nivel de calidad de las muestras.
 *
 * @return HRESULT Resultado de la operación.
 * @retval S_OK Si la textura se creó correctamente.
 * @retval E_POINTER Si el dispositivo no está inicializado.
 * @retval E_INVALIDARG Si las dimensiones son inválidas.
 */
HRESULT
Texture2D::init(
  Device& device,
  unsigned int width,
  unsigned int height,
  DXGI_FORMAT Format,
  unsigned int BindFlags,
  unsigned int sampleCount,
  unsigned int qualityLevels)
{
  if (!device.getDevice())
  {
    ERROR("Texture2D", "init", "Device is not initialized.");
    return E_POINTER;
  }

  if (width == 0 || height == 0)
  {
    ERROR("Texture2D", "init", "Width and height must be greater than 0.");
    return E_INVALIDARG;
  }

  D3D11_TEXTURE2D_DESC desc;
  memset(&desc, 0, sizeof(desc));

  desc.Width = width;
  desc.Height = height;
  desc.Format = Format;
  desc.MipLevels = 1;
  desc.ArraySize = 1;
  desc.SampleDesc.Count = sampleCount;
  desc.SampleDesc.Quality = qualityLevels;
  desc.Usage = D3D11_USAGE_DEFAULT;
  desc.BindFlags = BindFlags;
  desc.CPUAccessFlags = 0;
  desc.MiscFlags = 0;

  HRESULT hr = device.CreateTexture2D(
    &desc,
    nullptr,
    &m_texture
  );

  if (FAILED(hr))
  {
    ERROR(
      "Texture2D",
      "init",
      "Failed to create texture."
    );

    return hr;
  }

  return S_OK;
}

/**
 * @brief Inicializa una textura a partir de otra textura.
 *
 * @param device Referencia al dispositivo gráfico.
 * @param textureRef Textura de referencia.
 * @param format Formato de la textura.
 *
 * @return HRESULT Resultado de la operación.
 */
HRESULT
Texture2D::init(
  Device& device,
  Texture2D& textureRef,
  DXGI_FORMAT format)
{
  return E_NOTIMPL;
}

/**
 * @brief Asigna la textura al contexto gráfico para su renderizado.
 *
 * Verifica que el contexto y el recurso de textura estén inicializados.
 * Posteriormente asigna la textura al pixel shader.
 *
 * @param deviceContext Referencia al contexto gráfico de DirectX 11.
 * @param StartSlot Posición inicial donde se asignará la textura.
 * @param NumViews Cantidad de recursos de textura que se asignarán.
 */
void
Texture2D::render(
  DeviceContext& deviceContext,
  unsigned int StartSlot,
  unsigned int NumViews)
{
  if (!deviceContext.getDeviceContext())
  {
    ERROR("Texture2D", "render", "Device context is not initialized.");
    return;
  }

  if (!m_textureFromImg)
  {
    ERROR("Texture2D", "render", "Shader resource view is not initialized.");
    return;
  }

  deviceContext.getDeviceContext()->PSSetShaderResources(
    StartSlot,
    NumViews,
    &m_textureFromImg
  );
}

/**
 * @brief Libera los recursos utilizados por la textura.
 *
 * Comprueba si los recursos existen antes de liberarlos.
 * También limpia el nombre del archivo de textura.
 */
void
Texture2D::destroy()
{
  if (m_texture != nullptr)
  {
    SAFE_RELEASE(m_texture);
  }

  if (m_textureFromImg != nullptr)
  {
    SAFE_RELEASE(m_textureFromImg);
  }

  m_textureName.clear();
}

/**
 * @brief Inicializa una textura utilizando un archivo de imagen.
 *
 * Comprueba que el dispositivo gráfico esté disponible antes
 * de continuar con el proceso de carga.
 *
 * @param device Referencia al dispositivo gráfico de DirectX 11.
 * @param textureName Ruta y nombre del archivo de imagen.
 * @param texture Referencia al objeto Texture2D que recibirá los recursos.
 *
 * @return HRESULT Resultado de la operación.
 * @retval E_POINTER Si el dispositivo no está inicializado.
 * @retval E_NOTIMPL Si la carga de imágenes no está implementada.
 */
HRESULT
Texture2D::InitTextureFromImage(
  Device& device,
  const std::string& textureName,
  Texture2D& texture)
{
  if (!device.getDevice())
  {
    ERROR(
      "Texture2D",
      "InitTextureFromImage",
      "Device is not initialized."
    );

    return E_POINTER;
  }

  return E_NOTIMPL;
}

/**
 * @brief Crea un cubemap a partir de seis imágenes.
 *
 * @param device Referencia al dispositivo gráfico.
 * @param deviceContext Referencia al contexto gráfico.
 * @param facePaths Rutas de las seis caras del cubemap.
 * @param generateMips Indica si se generan mipmaps.
 *
 * @return HRESULT Resultado de la operación.
 */
HRESULT
Texture2D::CreateCubemap(
  Device& device,
  DeviceContext& deviceContext,
  const std::array<std::string, 6>& facePaths,
  bool generateMips)
{
  return E_NOTIMPL;
}
