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

/*******************************************************/
/********************* Constantes **********************/
/*******************************************************/

// Tiempo de peticiones HTTP JWT: tiempo de espera para las peticiones HTTP del token JWT en milisegundos
#define MAXIMO_INTENTOS_HTTP_JWT 20000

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
 * @param urlFirebase: URL de Firebase
 * @param clientId: ID de cliente de Firebase
 * 
 * @return void
 */
void obtenerTokenJWT(const String &urlFirebase, const String &clientId);

/**
 * Verifica si el token JWT de Firebase ha expirado
 * 
 * @return true si el token ha expirado, false en caso contrario
 */
bool tokenJWTExpirado();
 
/**
 * Obtiene el token JWT de Firebase internamente
 * 
 * @param urlFirebase: URL de Firebase
 * @param clientId: ID de cliente de Firebase
 * 
 * @return void
 */
void obtenerTokenJWTInternal(const String &urlFirebase, const String &clientId);

/**
 * Obtiene la expiración del token JWT de Firebase
 * 
 * @return void
 */
void obtenerExpiracionJWT();