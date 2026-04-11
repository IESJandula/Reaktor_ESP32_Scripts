#include "Jandula_Manager.h"

#include "Jandula_Commons.h"

/*****************************************************************/
/******************** Funciones del Manager **********************/
/*****************************************************************/

/**
 * Realiza la inicialización de los diferentes componentes de la biblioteca
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool setupJandulaBase()
{
  // Inicializamos la configuración base
  bool errorEncontrado = inicializarConfiguracionBase();

  // Si no se encontró ningún error mientras se inicializó la configuración base ...
  if (!errorEncontrado)
  {
    // Conectamos a la red WiFi
    errorEncontrado = conectarWiFi();
  }
      
  // Si no se encontró ningún error mientras se conectó a la red WiFi y la conexión a la red WiFi es correcta ...
  if (!errorEncontrado && WiFi.status() == WL_CONNECTED)
  {
    // ... entonces sincronizamos la hora con el servidor NTP
    errorEncontrado = sincronizarHoraConServidorNTP();
  }

  // Si no se encontró ningún error mientras se sincronizó la hora con el servidor NTP ...
  if (!errorEncontrado)
  {
    // Obtenemos la dirección MAC de la tarjeta WiFi
    macAddress = WiFi.macAddress();

    // Mostramos la dirección MAC del ESP32
    registrarLog("INFO: Dirección MAC: " + macAddress);

    // Obtenemos el token de Firebase
    obtenerTokenJWT();
  }
  
  // Devolvemos el resultado
  return errorEncontrado ;
}