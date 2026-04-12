#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// WiFi: sirve para manejar la comunicación WiFi
#include <WiFi.h>

// Jandula_Timestamp: gestión de estampas de tiempo
#include "Jandula_Timestamp.h"

/*******************************************************/
/******************** Constantes ***********************/
/*******************************************************/

// Máximo de logs: configuramos el número máximo de logs en memoria
#define MAX_LOGS 50

// Tamaño de la línea de log: definimos el tamaño máximo de cada línea
#define LOG_LINE_SIZE 128

/*******************************************************/
/**************** Variables Globales *******************/
/*******************************************************/

// serverWiFi: usamos este servidor para exponer los logs por WiFi
extern WiFiServer serverWiFi;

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
 * Enviamos los logs almacenados en el buffer circular a través del servidor WiFi
 * 
 * @return void
 */
void enviarLogsWiFi();

/**
 * Enviamos los logs almacenados en el buffer circular a un cliente WiFi concreto
 * 
 * @param cliente: cliente WiFi
 * @return void
 */
void enviarLogsWiFiCliente(WiFiClient& cliente);