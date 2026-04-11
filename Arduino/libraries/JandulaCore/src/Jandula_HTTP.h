#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// time.h: sirve para manejar fechas y horas
#include <time.h>

// HTTPClient: sirve para hacer peticiones HTTP
#include <HTTPClient.h>

// Jandula_Logging: biblioteca para manejar los logs
#include "Jandula_Logging.h"

// Jandula_Commons: constantes y variables globales comunes a todos los ficheros
#include <Jandula_Commons.h>

/*******************************************************/
/********************* Constantes **********************/
/*******************************************************/

// Zona horaria: sirve para configurar la zona horaria del ESP32
#define TZ_INFO "CET-1CEST,M3.5.0/02,M10.5.0/03"

// Tiempo de peticiones NTP: tiempo de espera para las peticiones NTP en milisegundos
#define MAXIMO_INTENTOS_NTP 5

// Intentos delay: sirve para configurar el delay entre intentos
#define INTENTOS_DELAY_NTP 1000

// Máximo de intentos HTTP de conexión: sirve para configurar el máximo de intentos para hacer peticiones HTTP de conexión
#define MAXIMO_INTENTOS_HTTP_CONEXION 5

// Intentos delay: sirve para configurar el delay entre intentos
#define INTENTOS_DELAY_HTTP 1000

/**
 * Sincroniza la hora con el servidor NTP y valida si la sincronización es correcta
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool sincronizarHoraConServidorNTP();

 /**
  * Inicia una conexión HTTP con reintentos
  * 
  * @param http: referencia al objeto HTTPClient
  * @param url: URL de la petición
  * @return true si la conexión se ha iniciado correctamente, false en caso contrario
  */
bool iniciarConexionHTTPConReintentos(HTTPClient& http, const String& url);