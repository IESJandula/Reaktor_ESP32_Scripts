#include "Jandula_Timestamp.h"

/**
 * Convierte un timestamp UNIX a una cadena de fecha y hora formateada
 * 
 * @param timestamp: timestamp UNIX
 * @return fechaYHoraFormateada: cadena de fecha y hora formateada
 */
String obtenerFechaYHoraDesdeTimestamp(unsigned long timestamp)
{
  // Convertimos el timestamp UNIX a un tiempo_t
  time_t timeStamp = (time_t)timestamp;

  // Convertimos el tiempo_t a una estructura tm
  struct tm* timeinfo = localtime(&timeStamp);

  // Formateamos la fecha y hora
  char fechaYHoraFormateada[30];
  strftime(fechaYHoraFormateada, sizeof(fechaYHoraFormateada), "%Y-%m-%d %H:%M:%S", timeinfo);

  // Devolvemos la fecha y hora formateada
  return fechaYHoraFormateada;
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