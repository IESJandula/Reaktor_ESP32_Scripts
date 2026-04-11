#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// WiFi: sirve para manejar la conexión a la red WiFi
#include <WiFi.h>

// Jandula_Logging: biblioteca para manejar los logs
#include "Jandula_Logging.h"

// Jandula_Commons: constantes y variables globales comunes a todos los ficheros
#include <Jandula_Commons.h>

/*******************************************************/
/******************** Constantes ***********************/
/*******************************************************/

// Intentos delay: sirve para configurar el delay entre intentos
#define INTENTOS_DELAY_WIFI 1000

/*******************************************************/
/****************** Funciones WIFI *********************/
/*******************************************************/

/**
 * Conecta el ESP32 a la red WiFi y valida si la conexión es correcta
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool conectarWiFi();