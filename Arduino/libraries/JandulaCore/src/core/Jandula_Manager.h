#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// Jandula_Configuration: biblioteca para manejar la configuración
#include "system/Jandula_Configuration.h"

// Jandula_JWT: biblioteca para manejar el token JWT
#include "network/Jandula_JWT.h"

// WiFi: biblioteca para manejar la conexión a la red WiFi
#include "network/Jandula_WIFI.h"

// Jandula_HTTP: biblioteca para manejar las peticiones HTTP
#include "network/Jandula_HTTP.h"

// Jandula_Logging: biblioteca para manejar los logs
#include "system/Jandula_Logging.h"

/************************************************/
/***************** Variables ********************/
/************************************************/

// wifiSSID: sirve para almacenar el SSID de la red WiFi
extern String wifiSSID;

// wifiPassword: sirve para almacenar la contraseña de la red WiFi
extern String wifiPassword;

// urlFirebase: sirve para almacenar la URL de Firebase
extern String urlFirebase;

// clientId: sirve para almacenar el ID del cliente de Firebase
extern String clientId;

/***************************************************************************/
/*** Funciones relacionadas con la inicialización de los componentes base **/
/***************************************************************************/

/**
 * Realiza la inicialización de los diferentes componentes de la biblioteca
 * 
 * @return void
 */
void setupJandulaBase();