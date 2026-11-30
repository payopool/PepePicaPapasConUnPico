
#include <Engine/Engine.h>
#include <Engine/MeshComponent.h>
#include <Engine/Prerequisitos.h>

#include <Rendering/Buffer.h>
#include <Rendering/Device.h>
#include <Rendering/DeviceContext.h>
#include <Rendering/Texture2D.h>
#include <Rendering/RenderTargetView.h>
#include <Rendering/DepthStencilView.h>
#include <Rendering/ResterizerState.h>

/**
 * @struct Engine::Implementation
 * @brief Contiene los recursos y la implementación interna del motor gráfico.
 *
 * Almacena los objetos necesarios para inicializar Direct3D 11,
 * crear la geometría, configurar los shaders y renderizar la escena.
 */
struct Engine::Implementation {

  /**
   * @struct TransformBuffer
   * @brief Almacena la matriz de transformación del objeto.
   *
   * Se utiliza como Constant Buffer para enviar la matriz
   * World View Projection al Vertex Shader.
   */
  struct alignas(16) TransformBuffer {
    DirectX::XMFLOAT4X4 worldViewProjection;
  };

  /** @brief Identificador de la ventana donde se renderiza la escena. */
  HWND windowHandle = nullptr;

  /** @brief Ancho de la ventana de renderizado. */
  std::uint32_t width = 0;

  /** @brief Alto de la ventana de renderizado. */
  std::uint32_t height = 0;

  /** @brief Dispositivo principal de Direct3D. */
  Device device;

  /** @brief Contexto utilizado para ejecutar operaciones gráficas. */
  DeviceContext deviceContext;

  /** @brief Swap Chain encargado de presentar los fotogramas en pantalla. */
  IDXGISwapChain* swapChain = nullptr;

  /** @brief Vista del buffer donde se dibuja la escena. */
  RenderTargetView renderTargetView;

  /** @brief Textura que almacena el Back Buffer del Swap Chain. */
  Texture2D backBuffer;

  /** @brief Textura utilizada para almacenar la información de profundidad. */
  Texture2D depthStencilBuffer;

  /** @brief Vista utilizada para acceder al Depth Stencil Buffer. */
  DepthStencilView depthStencilView;

  /** @brief Buffer que almacena los vértices de la geometría. */
  Buffer vertexBuffer;

  /** @brief Buffer que almacena los índices de la geometría. */
  Buffer indexBuffer;

  /** @brief Buffer constante utilizado para enviar las transformaciones al shader. */
  ID3D11Buffer* transformBuffer = nullptr;

  /** @brief Estado de rasterización utilizado durante el renderizado. */
  RasterizerState rasterizerState;

  /** @brief Tiempo inicial utilizado para calcular la animación. */
  std::chrono::steady_clock::time_point startTime{};

  /** @brief Componente que almacena los datos de la malla. */
  MeshComponent mesh;

  /** @brief Puntero al Vertex Shader. */
  ID3D11VertexShader* vertexShader = nullptr;

  /** @brief Puntero al Pixel Shader. */
  ID3D11PixelShader* pixelShader = nullptr;

  /** @brief Define la estructura de entrada de los vértices. */
  ID3D11InputLayout* inputLayout = nullptr;

  /**
   * @brief Compila un archivo de shader.
   *
   * Utiliza Direct3D para compilar el código HLSL y generar
   * un bloque de código que posteriormente puede utilizarse
   * para crear un shader.
   *
   * @param filename Ruta del archivo HLSL.
   * @param entryPoint Nombre de la función principal del shader.
   * @param shaderModel Modelo de shader que se utilizará.
   * @param shaderBlob Dirección donde se almacena el resultado de la compilación.
   * @return true si la compilación fue exitosa; false si ocurrió un error.
   */
  static bool CompileShader(
    const wchar_t* filename,
    const char* entryPoint,
    const char* shaderModel,
    ID3DBlob** shaderBlob) noexcept {

    if (!filename || !entryPoint || !shaderModel || !shaderBlob) {
      return false;
    }

    *shaderBlob = nullptr;

    UINT compileFlags = D3DCOMPILE_ENABLE_STRICTNESS;

#ifdef _DEBUG
    compileFlags |= D3DCOMPILE_DEBUG;
    compileFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
#else
    compileFlags |= D3DCOMPILE_OPTIMIZATION_LEVEL3;
#endif

    ID3DBlob* errors = nullptr;

    const HRESULT result = D3DCompileFromFile(
      filename,
      nullptr,
      D3D_COMPILE_STANDARD_FILE_INCLUDE,
      entryPoint,
      shaderModel,
      compileFlags,
      0,
      shaderBlob,
      &errors
    );

    if (errors) {
      OutputDebugStringA(
        static_cast<const char*>(errors->GetBufferPointer())
      );

      SAFE_RELEASE(errors);
    }

    if (FAILED(result)) {
      SafeRelease(*shaderBlob);
      *shaderBlob = nullptr;
      return false;
    }

    return true;
  }

  /**
   * @brief Libera los recursos de Direct3D y reinicia el estado del motor.
   *
   * Libera los buffers, shaders, vistas, texturas, dispositivos y demás
   * recursos utilizados durante la ejecución del motor.
   * También restablece los valores de la ventana y de la malla.
   */
  void ReleaseResources() noexcept {

    rasterizerState.destroy();

    SafeRelease(transformBuffer);

    indexBuffer.destroy();
    vertexBuffer.destroy();

    SafeRelease(inputLayout);
    SafeRelease(pixelShader);
    SafeRelease(vertexShader);

    depthStencilView.destroy();
    depthStencilBuffer.destroy();

    renderTargetView.destroy();

    SafeRelease(swapChain);

    backBuffer.destroy();

    deviceContext.destroy();
    device.destroy();

    mesh.m_vertex.clear();
    mesh.m_index.clear();

    mesh.m_numVertex = 0;
    mesh.m_numIndex = 0;

    windowHandle = nullptr;
    width = 0;
    height = 0;
  }
};

/**
 * @brief Constructor del motor gráfico.
 *
 * Reserva memoria para la implementación interna utilizando
 * una asignación que no lanza excepciones.
 */
Engine::Engine() noexcept
  : m_implementation(new (std::nothrow) Implementation{}) {}

/**
 * @brief Destructor del motor gráfico.
 *
 * Apaga el motor, libera sus recursos y elimina la implementación interna.
 */
Engine::~Engine() noexcept {

  Shutdown();

  delete m_implementation;
  m_implementation = nullptr;
}

/**
 * @brief Inicializa el motor gráfico.
 *
 * Configura Direct3D 11, crea el Swap Chain, los buffers de profundidad,
 * las vistas de renderizado, los shaders, la geometría y los estados
 * necesarios para dibujar la escena.
 *
 * Si falla la creación del dispositivo mediante hardware, intenta
 * utilizar WARP como alternativa.
 *
 * @param nativeWindow Identificador de la ventana donde se mostrará la escena.
 * @param width Ancho de la ventana.
 * @param height Alto de la ventana.
 * @return true si la inicialización se completó correctamente; false en caso contrario.
 */
bool Engine::Initialize(
  void* nativeWindow,
  std::uint32_t width,
  std::uint32_t height) noexcept {

  if (!m_implementation || !nativeWindow || width == 0 || height == 0) {
    return false;
  }

  Implementation& engine = *m_implementation;

  engine.ReleaseResources();

  engine.windowHandle = static_cast<HWND>(nativeWindow);
  engine.width = width;
  engine.height = height;

  // Inicializa Direct3D.
  DXGI_SWAP_CHAIN_DESC swapChainDescription{};

  swapChainDescription.BufferCount = 2;

  swapChainDescription.BufferDesc.Width = engine.width;
  swapChainDescription.BufferDesc.Height = engine.height;

  swapChainDescription.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

  swapChainDescription.BufferDesc.RefreshRate.Numerator = 60;
  swapChainDescription.BufferDesc.RefreshRate.Denominator = 1;

  swapChainDescription.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

  swapChainDescription.OutputWindow = engine.windowHandle;

  swapChainDescription.SampleDesc.Count = 1;
  swapChainDescription.SampleDesc.Quality = 0;

  swapChainDescription.Windowed = TRUE;
  swapChainDescription.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

  // Crea el dispositivo y el Swap Chain.
  constexpr D3D_FEATURE_LEVEL featureLevels[]{
      D3D_FEATURE_LEVEL_11_0
  };

  D3D_FEATURE_LEVEL selectedFeatureLevel{};

  HRESULT result = D3D11CreateDeviceAndSwapChain(
    nullptr,
    D3D_DRIVER_TYPE_HARDWARE,
    nullptr,
    0,
    featureLevels,
    ARRAYSIZE(featureLevels),
    D3D11_SDK_VERSION,
    &swapChainDescription,
    &engine.swapChain,
    engine.device.getDeviceAddress(),
    &selectedFeatureLevel,
    engine.deviceContext.getDeviceContextAddress()
  );

  // Si falla la GPU física, utiliza WARP.
  if (FAILED(result)) {

    SafeRelease(engine.swapChain);

    engine.deviceContext.destroy();
    engine.device.destroy();

    result = D3D11CreateDeviceAndSwapChain(
      nullptr,
      D3D_DRIVER_TYPE_WARP,
      nullptr,
      0,
      featureLevels,
      ARRAYSIZE(featureLevels),
      D3D11_SDK_VERSION,
      &swapChainDescription,
      &engine.swapChain,
      engine.device.getDeviceAddress(),
      &selectedFeatureLevel,
      engine.deviceContext.getDeviceContextAddress()
    );
  }

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear Device y SwapChain.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Obtiene el Back Buffer del Swap Chain.
  result = engine.swapChain->GetBuffer(
    0,
    __uuidof(ID3D11Texture2D),
    reinterpret_cast<void**>(
      engine.backBuffer.GetTextureAddress()
      )
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al obtener el back buffer del swap chain.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Crea el Render Target View.
  result = engine.renderTargetView.init(
    engine.device,
    engine.backBuffer,
    D3D11_RTV_DIMENSION_TEXTURE2D,
    DXGI_FORMAT_R8G8B8A8_UNORM
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el render target view.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Crea el Depth Stencil Buffer.
  result = engine.depthStencilBuffer.init(
    engine.device,
    engine.width,
    engine.height,
    DXGI_FORMAT_D24_UNORM_S8_UINT,
    D3D11_BIND_DEPTH_STENCIL
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el depth stencil buffer.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Crea la vista del Depth Stencil Buffer.
  result = engine.depthStencilView.init(
    engine.device,
    engine.depthStencilBuffer,
    DXGI_FORMAT_D24_UNORM_S8_UINT,
    D3D11_DSV_DIMENSION_TEXTURE2D
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el depth stencil view.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Configura el Viewport.
  D3D11_VIEWPORT viewport{};

  viewport.TopLeftX = 0.0f;
  viewport.TopLeftY = 0.0f;

  viewport.Width = static_cast<float>(engine.width);
  viewport.Height = static_cast<float>(engine.height);

  viewport.MinDepth = 0.0f;
  viewport.MaxDepth = 1.0f;

  engine.deviceContext.RSSetViewports(1, &viewport);

  // Compila los shaders.
  ID3DBlob* vertexShaderBlob = nullptr;
  ID3DBlob* pixelShaderBlob = nullptr;

  if (!Implementation::CompileShader(
    L"shaders\\Cube.hlsl",
    "VSMain",
    "vs_5_0",
    &vertexShaderBlob)) {

    OutputDebugStringA(
      "ERROR: Fallo al compilar el vertex shader.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  if (!Implementation::CompileShader(
    L"shaders\\Cube.hlsl",
    "PSMain",
    "ps_5_0",
    &pixelShaderBlob)) {

    OutputDebugStringA(
      "ERROR: Fallo al compilar el pixel shader.\n"
    );

    SafeRelease(vertexShaderBlob);

    engine.ReleaseResources();
    return false;
  }

  // Crea el Vertex Shader.
  result = engine.device.CreateVertexShader(
    vertexShaderBlob->GetBufferPointer(),
    vertexShaderBlob->GetBufferSize(),
    nullptr,
    &engine.vertexShader
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el vertex shader.\n"
    );

    SafeRelease(pixelShaderBlob);
    SafeRelease(vertexShaderBlob);

    engine.ReleaseResources();
    return false;
  }

  // Crea el Pixel Shader.
  result = engine.device.CreatePixelShader(
    pixelShaderBlob->GetBufferPointer(),
    pixelShaderBlob->GetBufferSize(),
    nullptr,
    &engine.pixelShader
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el pixel shader.\n"
    );

    SafeRelease(pixelShaderBlob);
    SafeRelease(vertexShaderBlob);

    engine.ReleaseResources();
    return false;
  }

  // Describe los elementos de entrada de los vértices.
  constexpr D3D11_INPUT_ELEMENT_DESC inputElements[]{
      {
          "POSITION",
          0,
          DXGI_FORMAT_R32G32B32_FLOAT,
          0,
          static_cast<UINT>(offsetof(Vertex, position)),
          D3D11_INPUT_PER_VERTEX_DATA,
          0
      },
      {
          "COLOR",
          0,
          DXGI_FORMAT_R32G32B32A32_FLOAT,
          0,
          static_cast<UINT>(offsetof(Vertex, color)),
          D3D11_INPUT_PER_VERTEX_DATA,
          0
      }
  };

  result = engine.device.CreateInputLayout(
    inputElements,
    ARRAYSIZE(inputElements),
    vertexShaderBlob->GetBufferPointer(),
    vertexShaderBlob->GetBufferSize(),
    &engine.inputLayout
  );

  SafeRelease(pixelShaderBlob);
  SafeRelease(vertexShaderBlob);

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el input layout.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Define los vértices del cubo.
  constexpr Vertex vertices[]{
    // Frente
    {
        { -1.0f,  1.0f, -1.0f },
        {  1.0f,  0.0f,  0.0f, 1.0f }
    },
    {
        {  1.0f,  1.0f, -1.0f },
        {  0.0f,  1.0f,  0.0f, 1.0f }
    },
    {
        {  1.0f, -1.0f, -1.0f },
        {  0.0f,  0.0f,  1.0f, 1.0f }
    },
    {
        { -1.0f, -1.0f, -1.0f },
        {  1.0f,  1.0f,  0.0f, 1.0f }
    },

    // Atrás
    {
        { -1.0f,  1.0f, 1.0f },
        {  1.0f,  0.0f, 1.0f, 1.0f }
    },
    {
        {  1.0f,  1.0f, 1.0f },
        {  0.0f,  1.0f, 1.0f, 1.0f }
    },
    {
        {  1.0f, -1.0f, 1.0f },
        {  1.0f,  1.0f, 1.0f, 1.0f }
    },
    {
        { -1.0f, -1.0f, 1.0f },
        {  0.2f,  0.4f, 1.0f, 1.0f }
    }
  };

  // Guarda los vértices en el Mesh Component.
  for (const auto& vertex : vertices) {
    engine.mesh.m_vertex.push_back(vertex);
  }

  engine.mesh.m_numVertex =
    static_cast<int>(engine.mesh.m_vertex.size());

  // Crea el Vertex Buffer.
  result = engine.vertexBuffer.init(
    engine.device,
    engine.mesh,
    D3D11_BIND_VERTEX_BUFFER
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el vertex buffer.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Define los índices del cubo.
  constexpr unsigned int indices[]{
    // Frente
    0, 1, 2,
    0, 2, 3,

    // Atrás
    5, 4, 7,
    5, 7, 6,

    // Izquierda
    4, 0, 3,
    4, 3, 7,

    // Derecha
    1, 5, 6,
    1, 6, 2,

    // Arriba
    4, 5, 1,
    4, 1, 0,

    // Abajo
    3, 2, 6,
    3, 6, 7
  };

  // Guarda los índices en el Mesh Component.
  for (const auto& index : indices) {
    engine.mesh.m_index.push_back(index);
  }

  engine.mesh.m_numIndex =
    static_cast<int>(engine.mesh.m_index.size());

  // Crea el Index Buffer.
  result = engine.indexBuffer.init(
    engine.device,
    engine.mesh,
    D3D11_BIND_INDEX_BUFFER
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el index buffer.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Crea el Constant Buffer para las transformaciones.
  D3D11_BUFFER_DESC transformBufferDescription{};

  transformBufferDescription.ByteWidth =
    sizeof(Implementation::TransformBuffer);

  transformBufferDescription.Usage = D3D11_USAGE_DEFAULT;

  transformBufferDescription.BindFlags =
    D3D11_BIND_CONSTANT_BUFFER;

  result = engine.device.CreateBuffer(
    &transformBufferDescription,
    nullptr,
    &engine.transformBuffer
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el transform buffer.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  // Inicializa el Rasterizer State.
  result = engine.rasterizerState.init(
    engine.device,
    D3D11_FILL_SOLID,
    D3D11_CULL_NONE,
    false,
    true
  );

  if (FAILED(result)) {
    OutputDebugStringA(
      "ERROR: Fallo al crear el rasterizer state.\n"
    );

    engine.ReleaseResources();
    return false;
  }

  engine.startTime = std::chrono::steady_clock::now();

  return true;
}

/**
 * @brief Renderiza el fotograma actual.
 *
 * Limpia el Render Target y el Depth Stencil, calcula las matrices
 * de transformación, configura los buffers y shaders, dibuja la
 * geometría y presenta el resultado en pantalla.
 */
void Engine::Render() noexcept {

  if (!m_implementation) {
    return;
  }

  Implementation& engine = *m_implementation;

  if (!engine.deviceContext.getDeviceContext() ||
    !engine.swapChain ||
    !engine.renderTargetView.getRenderTargetView() ||
    !engine.depthStencilView.getDepthStencilView() ||
    !engine.vertexBuffer.getBuffer() ||
    !engine.indexBuffer.getBuffer() ||
    !engine.transformBuffer ||
    !engine.inputLayout ||
    !engine.vertexShader ||
    !engine.pixelShader) {

    return;
  }

  constexpr float clearColor[]{
      0.03f,
      0.04f,
      0.08f,
      1.0f
  };

  // Limpia y configura el Render Target.
  engine.renderTargetView.render(
    engine.deviceContext,
    engine.depthStencilView,
    1,
    clearColor
  );

  // Limpia el Depth Stencil.
  engine.depthStencilView.render(engine.deviceContext);

  // Calcula el tiempo transcurrido.
  const auto currentTime = std::chrono::steady_clock::now();

  const float elapsedSeconds =
    std::chrono::duration<float>(
      currentTime - engine.startTime
    ).count();

  using namespace DirectX;

  // Matriz de transformación del cubo.
  const XMMATRIX world =
    XMMatrixRotationX(elapsedSeconds * 0.4f) *
    XMMatrixRotationY(elapsedSeconds * 0.8f);

  // Configuración de la cámara.
  const XMVECTOR cameraPosition =
    XMVectorSet(0.0f, 1.5f, -5.0f, 1.0f);

  const XMVECTOR cameraTarget =
    XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);

  const XMVECTOR cameraUp =
    XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

  const XMMATRIX view =
    XMMatrixLookAtLH(
      cameraPosition,
      cameraTarget,
      cameraUp
    );

  // Configuración de la proyección.
  const float aspectRatio =
    static_cast<float>(engine.width) /
    static_cast<float>(engine.height);

  const XMMATRIX projection =
    XMMatrixPerspectiveFovLH(
      XM_PIDIV4,
      aspectRatio,
      0.1f,
      100.0f
    );

  // Actualiza la matriz World View Projection.
  Implementation::TransformBuffer transform{};

  XMStoreFloat4x4(
    &transform.worldViewProjection,
    XMMatrixTranspose(world * view * projection)
  );

  engine.deviceContext.UpdateSubresource(
    engine.transformBuffer,
    0,
    nullptr,
    &transform,
    0,
    0
  );

  // Configura los buffers de geometría.
  engine.vertexBuffer.render(
    engine.deviceContext,
    0,
    1
  );

  engine.indexBuffer.render(
    engine.deviceContext,
    0,
    1,
    false,
    DXGI_FORMAT_R32_UINT
  );

  // Configura el Input Layout y la topología.
  engine.deviceContext.IASetInputLayout(
    engine.inputLayout
  );

  engine.deviceContext.IASetPrimitiveTopology(
    D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
  );

  // Configura el Rasterizer State.
  engine.rasterizerState.render(
    engine.deviceContext
  );

  // Configura los shaders.
  engine.deviceContext.VSSetShader(
    engine.vertexShader,
    nullptr,
    0
  );

  engine.deviceContext.VSSetConstantBuffers(
    0,
    1,
    &engine.transformBuffer
  );

  engine.deviceContext.PSSetShader(
    engine.pixelShader,
    nullptr,
    0
  );

  // Dibuja el cubo.
  engine.deviceContext.DrawIndexed(
    36,
    0,
    0
  );

  // Presenta el resultado en pantalla.
  engine.swapChain->Present(1, 0);
}

/**
 * @brief Actualiza la lógica del motor.
 *
 * Actualmente, esta función no realiza ninguna operación.
 */
void Engine::Update() noexcept {}

/**
 * @brief Apaga el motor gráfico.
 *
 * Comprueba que exista una implementación interna y libera
 * los recursos utilizados por el motor.
 */
void Engine::Shutdown() noexcept {

  if (m_implementation) {
    m_implementation->ReleaseResources();
  }
}
