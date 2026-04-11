#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// HTTPClient: sirve para hacer peticiones HTTP
#include <HTTPClient.h>

// WiFiClientSecure: sirve para hacer peticiones HTTPS
#include <WiFiClientSecure.h>

// base64: biblioteca para manejar el Base64
#include "utils/base64.hpp"

// time.h: sirve para manejar fechas y horas
#include <time.h>

// ArduinoJson: biblioteca para manejar JSON
#include <ArduinoJson.h>

// Jandula_Logging: logging de los datos
#include "Jandula_Logging.h"

// Jandula_HTTP: envío de peticiones HTTP
#include "Jandula_HTTP.h"

// Jandula_Commons: constantes y variables globales comunes a todos los ficheros
#include <Jandula_Commons.h>

/*******************************************************/
/**************** Variables Globales *******************/
/*******************************************************/

// tokenJWT: sirve para almacenar el token JWT de Firebase
extern String tokenJWT;

// expiracionTokenJWT: sirve para almacenar la fecha de expiración del token JWT
extern unsigned long expiracionTokenJWT;

/*******************************************************/
/****************** Funciones JWT **********************/
/*******************************************************/

/**
 * Obtiene el token JWT válido de Firebase
 * 
 * @return void
 */
void obtenerTokenJWT();

/**
 * Verifica si el token JWT de Firebase ha expirado
 * 
 * @return true si el token ha expirado, false en caso contrario
 */
bool tokenJWTExpirado();
 
/**
 * Obtiene el token JWT de Firebase internamente
 * 
 * @return void
 */
void obtenerTokenJWTInternal();

/**
 * Obtiene la expiración del token JWT de Firebase
 * 
 * @return void
 */
void obtenerExpiracionJWT();