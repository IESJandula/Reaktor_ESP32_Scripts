#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// Jandula_Configuration: biblioteca para manejar la configuración
#include "Jandula_Configuration.h"

// Jandula_JWT: biblioteca para manejar el token JWT
#include "Jandula_JWT.h"

// WiFi: biblioteca para manejar la conexión a la red WiFi
#include "Jandula_WIFI.h"

// Jandula_HTTP: biblioteca para manejar las peticiones HTTP
#include "Jandula_HTTP.h"

// Jandula_Logging: biblioteca para manejar los logs
#include "Jandula_Logging.h"

// Jandula_Commons: constantes y variables globales comunes a todos los ficheros
#include <Jandula_Commons.h>

/***************************************************************************/
/*** Funciones relacionadas con la inicialización de los componentes base **/
/***************************************************************************/

/**
 * Realiza la inicialización de los diferentes componentes de la biblioteca
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool setupJandulaBase();