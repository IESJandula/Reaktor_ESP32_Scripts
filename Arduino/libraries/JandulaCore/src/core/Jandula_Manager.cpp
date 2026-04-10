#include "Jandula_Manager.h"

/*******************************************************/
/****************** Variables globales *****************/
/*******************************************************/

// wifiSSID: sirve para almacenar el SSID de la red WiFi
String wifiSSID;

// wifiPassword: sirve para almacenar la contraseña de la red WiFi
String wifiPassword;

// urlFirebase: sirve para almacenar la URL de Firebase
String urlFirebase;

// clientId: sirve para almacenar el ID del cliente de Firebase
String clientId;

/*****************************************************************/
/******************** Funciones del Manager **********************/
/*****************************************************************/

/**
 * Realiza la inicialización de los diferentes componentes de la biblioteca
 * 
 * @return void
 */
void setupJandulaBase()
{
  // Inicializamos la configuración base
  bool errorEncontrado = inicializarConfiguracionBase();

  // Si no se encontró ningún error mientras se inicializó la configuración base ...
  if (!errorEncontrado)
  {
    // Conectamos a la red WiFi
    errorEncontrado = conectarWiFi(wifiSSID, wifiPassword);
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
    String macAddress = WiFi.macAddress();
  
    // Mostramos la dirección MAC de la tarjeta WiFi
    registrarLog("INFO", "MAC guardada: " + macAddress);

    // Obtenemos el token de Firebase
    obtenerTokenJWT(urlFirebase, clientId);
  }
}