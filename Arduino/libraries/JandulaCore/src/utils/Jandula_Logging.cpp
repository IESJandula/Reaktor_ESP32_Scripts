#include "Jandula_Logging.h"

/*******************************************************/
/**************** Variables globales *******************/
/*******************************************************/

// SerialBT: sirve para almacenar el objeto BluetoothSerial
BluetoothSerial SerialBT;

/*****************************************************/
/******* Funciones relacionadas con el logging *******/
/*****************************************************/

/**
 * Inicializa la comunicación Bluetooth
 * 
 * @param macAddress: dirección MAC del ESP32
 * @return void
 */
void inicializarBluetooth(const String &macAddress)
{
  // Inicializamos el objeto BluetoothSerial
  SerialBT.begin(macAddress);
}

/**
 * Registra una línea de log en Serial y en SD con rollover
 *
 * @param mensaje: mensaje del log
 * @return void
 */
void registrarLog(const String& mensaje)
{
  // Creamos la línea de log
  String lineaLog = obtenerMarcaTemporalLog() + " " + mensaje;
   
  // Mostramos la línea de log en Serial
  Serial.println(lineaLog);
   
  // Enviamos el mensaje vía Bluetooth
  SerialBT.println(lineaLog);
}