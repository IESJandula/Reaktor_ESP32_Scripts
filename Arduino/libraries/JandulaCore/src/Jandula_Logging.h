#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// WiFi: sirve para manejar la comunicación WiFi
#include <WiFi.h>

// WebServer: sirve para manejar el servidor HTTP
#include <WebServer.h>

// Jandula_Timestamp: gestión de estampas de tiempo
#include "Jandula_Timestamp.h"

// Jandula_Commons: constantes y variables globales comunes a todos los ficheros
#include <Jandula_Commons.h>

/*******************************************************/
/******************** Constantes ***********************/
/*******************************************************/

// Puerto HTTP: puerto para el servidor HTTP
#define DEBUG_PORT 80

// SSID del AP: SSID del AP para el logging
#define DEBUG_AP_SSID ""

// Contraseña del AP: contraseña del AP para el logging
#define DEBUG_AP_PASSWORD ""

// Máximo de logs: configuramos el número máximo de logs en memoria
#define MAX_LOGS 50

// Tamaño de la línea de log: definimos el tamaño máximo de cada línea
#define LOG_LINE_SIZE 128

// HTML_HEADER: cabecera HTML común a todas las páginas
extern const char* HTML_HEADER;

// HTML_FOOTER: pie de página HTML común a todas las páginas
extern const char* HTML_FOOTER;

/*******************************************************/
/**************** Variables Globales *******************/
/*******************************************************/

// webServer: usamos este servidor HTTP para exponer los logs
extern WebServer webServer;

// logBuffer: almacenamos los logs en un buffer circular en memoria (formato char para optimizar)
extern char logBuffer[MAX_LOGS][LOG_LINE_SIZE];

// logIndex: llevamos el control de la posición actual en el buffer circular
extern int logIndex;

/*******************************************************/
/********* Funciones relacionadas con los logs *********/
/*******************************************************/

/**
 * Inicializamos el sistema de logging
 * 
 * @return void
 */
void inicializarLogging();

/**
 * Registramos una línea de log en memoria y por Serial
 *
 * @param mensaje: mensaje del log
 * @return void
 */
void registrarLog(const String& mensaje);

/**
 * Gestionamos el logging y la reconexión WiFi automática
 * 
 * @return void
 */
void loopLogging();

/**
 * Gestionamos la raíz del servidor HTTP
 * 
 * @return void
 */
void handleIndex();

/**
 * Gestionamos el estado del ESP32
 * 
 * @return void
 */
void handleStatus();

/**
 * Gestionamos el envío de logs
 * 
 * @return void
 */
void handleLogs();

/**
 * Gestionamos el reinicio del ESP32
 * 
 * @return void
 */
void handleReboot();