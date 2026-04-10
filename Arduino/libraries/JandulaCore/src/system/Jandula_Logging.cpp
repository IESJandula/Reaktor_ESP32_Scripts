#include "Jandula_Logging.h"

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
 * @param nivel: nivel del log (INFO, WARNING, ERROR)
 * @param mensaje: mensaje del log
 * @return void
 */
void registrarLog(const String& nivel, const String& mensaje)
{
  // Creamos la línea de log
  String lineaLog = obtenerMarcaTemporalLog() + " [" + nivel + "] " + mensaje;
   
  // Mostramos la línea de log en Serial
  Serial.println(lineaLog);
   
  // Enviamos el mensaje vía Bluetooth
  SerialBT.println(lineaLog);
}
 
/**
 * Obtiene la marca temporal del log
 * 
 * @return String: marca temporal del log
 */
String obtenerMarcaTemporalLog()
{
  // Obtenemos la marca temporal del log
  time_t ahora = time(nullptr);
 
  // Si la marca temporal es menor que 100000, devolvemos "1970-01-01 00:00:00"
  if (ahora < 100000)
  {
    return "1970-01-01 00:00:00";
  }

  // Obtenemos la hora local
  struct tm tiempoLocal;
  localtime_r(&ahora, &tiempoLocal);

  // Creamos el buffer para la marca temporal
  char buffer[24];

  // Formateamos la marca temporal
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tiempoLocal);

  // Devolvemos la marca temporal
  return String(buffer);
}