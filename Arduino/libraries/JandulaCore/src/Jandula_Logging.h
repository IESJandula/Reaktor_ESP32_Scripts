#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// BluetoothSerial: sirve para manejar la comunicación Bluetooth
#include <BluetoothSerial.h>

// Jandula_Timestamp: gestión de estampas de tiempo
#include "Jandula_Timestamp.h"

/*******************************************************/
/**************** Variables Globales *******************/
/*******************************************************/

// SerialBT: sirve para almacenar el objeto BluetoothSerial
extern BluetoothSerial SerialBT;

/*******************************************************/
/********* Funciones relacionadas con los logs *********/
/*******************************************************/

/**
 * Inicializa el logging
 * 
 * @param macAddress: dirección MAC del ESP32
 * @return void
 */
void inicializarLogging(const String &macAddress);

/**
 * Registra una línea de log en Serial y en SD con rollover
 *
 * @param mensaje: mensaje del log
 * @return void
 */
void registrarLog(const String& mensaje);

/**
 * Envía un mensaje vía Bluetooth
 * 
 * @param mensaje: mensaje a enviar
 * @return void
 */
void enviarMensajeBluetooth(const String &mensaje);
