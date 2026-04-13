// Jandula_WIFI: biblioteca para manejar la conexión a la red WiFi
#include "Jandula_WIFI.h"

/*********************************************************************/
/******* Funciones relacionadas con la conexión a la red WiFi ********/
/*********************************************************************/

/**
 * Conecta el ESP32 a la red WiFi.
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool conectarWiFi()
{
    // Inicializamos el valor de error encontrado
    bool errorEncontrado = false;

    // Conectamos a la red WiFi
    WiFi.begin(wifiSSID.c_str(), wifiPassword.c_str());

    // Inicializamos el contador de intentos
    int intentos = 0;

    // Intentamos conectar a la red WiFi
    while (WiFi.status() != WL_CONNECTED && intentos < 30)
    {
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
        registrarLog(F("FATAL: No conectado WiFi"));
    }
    else
    {
        // Obtenemos la dirección IP del ESP32
        ipAddress = WiFi.localIP().toString();

        // Mostramos la dirección IP y MAC del ESP32
        registrarLog("INFO: Conexión a Internet establecida. Dirección IP: " + ipAddress);
    }

    // Devolvemos el valor de error encontrado
    return errorEncontrado;
}