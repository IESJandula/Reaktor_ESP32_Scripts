#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// BluetoothSerial: sirve para manejar la comunicación Bluetooth
#include <BluetoothSerial.h>

// time.h: sirve para manejar fechas y horas
#include <time.h>

/*******************************************************/
/**************** Variables Globales *******************/
/*******************************************************/

// SerialBT: sirve para almacenar el objeto BluetoothSerial
BluetoothSerial SerialBT;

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
 * @param nivel: nivel del log (INFO, WARNING, ERROR)
 * @param mensaje: mensaje del log
 * @return void
 */
 void registrarLog(const String& nivel, const String& mensaje);
 
 /**
  * Obtiene la marca temporal del log
  * 
  * @return String: marca temporal del log
  */
String obtenerMarcaTemporalLog();

/**
 * Envía un mensaje vía Bluetooth
 * 
 * @param mensaje: mensaje a enviar
 * @return void
 */
 void enviarMensajeBluetooth(const String &mensaje);
