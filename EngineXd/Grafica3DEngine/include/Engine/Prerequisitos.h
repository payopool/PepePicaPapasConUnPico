
/**
 * @file Prerequisitos.h
 * @brief Archivo de inclusión centralizado, definición de estructuras base,
 * macros de depuración, tipos enumerados y funciones del motor.
 */

#pragma once

#include "API.h"
#include <cstdint>
#include <DirectXMath.h>
#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <sstream>
#include <cstddef>
#include <chrono>
#include <new>

 // ============================================================
 // MACROS DE DEPURACIÓN Y GESTIÓN DE RECURSOS
 // ============================================================

 /**
  * @brief Macro para liberar de forma segura una interfaz de DirectX.
  *
  * Comprueba que el puntero no sea nulo, libera el recurso mediante
  * Release() y asigna nullptr al puntero.
  *
  * @param x Puntero al recurso de DirectX que se va a liberar.
  */
#ifndef SAFE_RELEASE
#define SAFE_RELEASE(x) \
{                       \
  if (x != nullptr)     \
  {                     \
    x->Release();       \
    x = nullptr;        \
  }                     \
}
#endif

  /**
   * @brief Macro para registrar mensajes de estado en la salida
   * de depuración de Windows.
   *
   * Genera un mensaje indicando la clase, el método y el estado
   * de creación del recurso.
   *
   * @param classObj Nombre de la clase que genera el mensaje.
   * @param method Nombre del método que genera el mensaje.
   * @param state Estado o descripción del recurso.
   */
#define MESSAGE(classObj, method, state)                      \
{                                                             \
   std::wostringstream os_;                                   \
   os_ << classObj << "::" << method << " : "                 \
       << "[CREATION OF RESOURCE : " << state << "] \n";      \
   OutputDebugStringW(os_.str().c_str());                     \
}

   /**
    * @brief Macro para registrar mensajes de error en la salida
    * de depuración de Windows.
    *
    * Utiliza un bloque try/catch para evitar que una excepción
    * durante la generación del mensaje impida su registro.
    *
    * @param classObj Nombre de la clase donde ocurrió el error.
    * @param method Nombre del método donde ocurrió el error.
    * @param errorMSG Descripción del error que se desea registrar.
    */
#ifndef ERROR
#define ERROR(classObj, method, errorMSG)                     \
{                                                             \
    try                                                       \
    {                                                         \
        std::wostringstream os_;                              \
        os_ << L"ERROR : " << classObj << L"::" << method     \
            << L" : " << errorMSG << L"\n";                   \
        OutputDebugStringW(os_.str().c_str());                \
    }                                                         \
    catch (...)                                               \
    {                                                         \
        OutputDebugStringW(L"Failed to log error message.\n");\
    }                                                         \
}
#endif

    // ============================================================
    // ESTRUCTURAS BÁSICAS DE GEOMETRÍA
    // ============================================================

    /**
     * @struct Vertex
     * @brief Define la estructura básica de un vértice con posición
     * espacial y color asociados.
     *
     * Almacena las coordenadas del vértice y sus componentes de color
     * RGBA, utilizadas para representar geometría en el motor gráfico.
     */
struct Vertex
{
  float position[3]; ///< Coordenadas espaciales del vértice (X, Y, Z).
  float color[4];    ///< Componentes de color RGBA (R, G, B, A).
};

// ============================================================
// ENUMERACIONES
// ============================================================

/**
 * @enum ExtensionType
 * @brief Define los tipos de extensiones de imagen utilizados
 * para la carga de texturas.
 *
 * Permite identificar el formato de archivo que se desea cargar.
 */
enum ExtensionType
{
  DDS = 0, ///< Formato DirectDraw Surface.
  PNG = 1, ///< Formato Portable Network Graphics.
  JPG = 2, ///< Formato Joint Photographic Experts Group.
  BMP = 3, ///< Formato Bitmap.
  TGA = 4  ///< Formato Truevision TGA.
};

/**
 * @enum ShaderType
 * @brief Identifica el tipo de shader que se desea utilizar
 * o configurar dentro del pipeline gráfico.
 */
enum ShaderType
{
  VERTEX, ///< Identifica al Vertex Shader.
  PIXEL   ///< Identifica al Pixel Shader.
};

// ============================================================
// FUNCIONES UTILITARIAS TEMPLADAS
// ============================================================

/**
 * @brief Función plantilla para liberar de manera segura
 * un objeto de DirectX mediante referencia a puntero.
 *
 * Comprueba que el objeto exista, libera sus recursos y
 * establece el puntero en nullptr.
 *
 * @tparam T Tipo de interfaz u objeto que se va a liberar.
 * @param object Referencia al puntero del objeto que se va a liberar.
 *
 * @note La función utiliza Release(), por lo que está destinada
 * a objetos que implementen este método de liberación.
 */
template<typename T>
void
SafeRelease(
  T*& object
) noexcept
{
  if (object != nullptr)
  {
    object->Release();
    object = nullptr;
  }
}

// ============================================================
// INTERFAZ C EXPORTADA (DLL)
// ============================================================

/**
 * @brief Agrupa las funciones exportadas del motor gráfico
 * mediante una interfaz compatible con C.
 *
 * Permite que otras aplicaciones interactúen con el motor
 * mediante funciones de inicialización, actualización,
 * renderizado y cierre.
 */
extern "C"
{
  /**
   * @brief Inicializa el motor gráfico a través de la interfaz externa en C.
   *
   * Recibe la ventana nativa y sus dimensiones para preparar
   * los recursos necesarios para el renderizado.
   *
   * @param hwnd Identificador de la ventana nativa.
   * @param width Ancho de la ventana de renderizado.
   * @param height Alto de la ventana de renderizado.
   *
   * @return true si la inicialización fue exitosa,
   * de lo contrario false.
   */
  ENGINE_API bool
    Engine_Initialize(
      HWND hwnd,
      int width,
      int height
    ) noexcept;

  /**
   * @brief Actualiza la lógica interna del motor gráfico.
   *
   * Se utiliza para ejecutar las operaciones de actualización
   * correspondientes a cada fotograma.
   */
  ENGINE_API void
    Engine_Update() noexcept;

  /**
   * @brief Ejecuta el proceso de renderizado de la escena gráfica.
   *
   * Se encarga de realizar las operaciones de dibujo
   * correspondientes al fotograma actual.
   */
  ENGINE_API void
    Engine_Render() noexcept;

  /**
   * @brief Apaga el motor gráfico y libera los recursos asignados.
   *
   * Permite finalizar el funcionamiento del motor y limpiar
   * los recursos utilizados durante su ejecución.
   */
  ENGINE_API void
    Engine_Shutdown() noexcept;
}
