// Jandula_WIFI: biblioteca para manejar la conexión a la red WiFi
#include "Jandula_WIFI.h"

/*********************************************************************/
/******* Funciones relacionadas con la conexión a la red WiFi ********/
/*********************************************************************/

/**
 * Conecta el ESP32 a la red WiFi.
 * 
 * @param wifiSSID: SSID de la red WiFi
 * @param wifiPassword: contraseña de la red WiFi
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool conectarWiFi(const String &wifiSSID, const String &wifiPassword)
{
    // Inicializamos el valor de error encontrado
    bool errorEncontrado = false;

    // Mostramos un mensaje de inicio de conexión
    registrarLog("INFO", "Iniciando conexión a la red WiFi SSID: " + wifiSSID);

    // Conectamos a la red WiFi
    WiFi.mode(WIFI_STA);
    WiFi.begin(wifiSSID.c_str(), wifiPassword.c_str());

    // Inicializamos el contador de intentos
    int intentos = 0;

    // Intentamos conectar a la red WiFi
    while (WiFi.status() != WL_CONNECTED && intentos < 30)
    {
        // Mostramos un punto de espera
        registrarLog("INFO", ".");

        // Incrementamos el contador de intentos
        intentos++;

        // Esperamos el tiempo de delay antes de reintentar
        delay(INTENTOS_DELAY_WIFI);
    }

    // Si no se conecta a la red WiFi, se muestra un mensaje de error
    if (WiFi.status() != WL_CONNECTED)
    {
        // Almacenamos el error encontrado
        errorEncontrado = true;

        // Mostramos un mensaje de error
        registrarLog("FATAL", "No se pudo conectar a la red WiFi");
    }
    else
    {
        // Mostramos un mensaje de conexión correcta
        registrarLog("INFO", "Conectado a la red WiFi");

        // Mostramos la IP de la red WiFi
        registrarLog("INFO", "IP de la red WiFi: " + WiFi.localIP().toString());
    }

    // Devolvemos el valor de error encontrado
    return errorEncontrado;
}