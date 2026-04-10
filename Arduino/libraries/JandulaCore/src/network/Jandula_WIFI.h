#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// WiFi: sirve para manejar la conexión a la red WiFi
#include <WiFi.h>

// Jandula_Logging: biblioteca para manejar los logs
#include "system/Jandula_Logging.h"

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
 * @param wifiSSID: SSID de la red WiFi
 * @param wifiPassword: contraseña de la red WiFi
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool conectarWiFi(const String &wifiSSID, const String &wifiPassword);