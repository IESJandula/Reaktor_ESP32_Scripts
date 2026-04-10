#include "Jandula_HTTP.h"

/*********************************************************************/
/***** Funciones relacionadas con la sincronización de la hora *******/
/*********************************************************************/

/**
 * Sincroniza la hora con el servidor NTP.
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 * 
 * @note Si la sincronización se realiza correctamente, se muestra un mensaje de sincronización correcta.
 * @note Si la sincronización no se realiza correctamente, se muestra un mensaje de error
 */
bool sincronizarHoraConServidorNTP()
{
  // Inicializamos el valor de error encontrado
  bool errorEncontrado = false;

  bool sincronizacionRealizada = false;

  // Mostramos un mensaje de inicio de sincronización
  registrarLog("INFO", "Iniciando sincronización de la hora con el servidor NTP");

  // Iniciamos la sincronización de la hora con el servidor NTP
  configTzTime(TZ_INFO, "pool.ntp.org", "time.nist.gov", "time.google.com");

  // Inicializamos la variable de sincronización realizada
  struct tm timeinfo;

  // Inicializamos el contador de intentos
  int intentos = 0;

  // Intentamos sincronizar la hora con el servidor NTP
  while (!sincronizacionRealizada && intentos < MAXIMO_INTENTOS_NTP)
  {
    // Si se obtiene la fecha y hora correctamente, se sale del bucle
    sincronizacionRealizada = getLocalTime(&timeinfo);

    // Si no se obtiene la fecha y hora correctamente, se reintenta la sincronización
    if (!sincronizacionRealizada)
    {
      // Mostramos un mensaje de error y se incrementa el contador de intentos
      registrarLog("INFO", ".");

      // Incrementamos el contador de intentos
      intentos++;

      // Esperamos el tiempo de delay antes de reintentar
      delay(INTENTOS_DELAY_NTP);
    }
    else
    {
      // Inicializamos la variable de fecha y hora formateada
      char formattedDate[30];

      // Formateamos la fecha y hora
      // %Y: Año (4 dígitos)
      // %m: Mes (2 dígitos)
      // %d: Día (2 dígitos)
      // %H: Hora (2 dígitos)
      // %M: Minuto (2 dígitos)
      // %S: Segundo (2 dígitos)
      strftime(formattedDate, sizeof(formattedDate), "%Y-%m-%d %H:%M:%S", &timeinfo);

      // Mostramos el mensaje de sincronización correcta
      registrarLog("INFO", "Fecha y hora sincronizada correctamente: " + String(formattedDate));
    }
  }

  // Si finalmente no se ha podido obtener la fecha y hora del servidor NTP,
  // se muestra un mensaje de error
  if (!sincronizacionRealizada)
  {
    // Almacenamos el error encontrado
    errorEncontrado = true;

    // Mostramos un mensaje de error
    registrarLog("FATAL", "No se ha podido obtener la fecha y hora del servidor NTP después de varios intentos.");
  }

  // Devolvemos el valor de error encontrado
  return errorEncontrado;
}

/**
 * Inicia una conexión HTTP con reintentos.
 * 
 * @param http Cliente HTTP.
 * @param url URL de la petición.
 * @return true si la conexión se establece correctamente, false en caso contrario.
 */
bool iniciarConexionHTTPConReintentos(HTTPClient& http, const String& url)
{
  // Inicializamos la variable de conexión establecida
  bool conexionEstablecida = false;

  // Inicializamos el contador de intentos
  int intentos = 0;
 
  // Intentamos establecer la conexión HTTP con reintentos
  while (!conexionEstablecida && intentos < MAXIMO_INTENTOS_HTTP_CONEXION)
  {
    // Intentamos establecer la conexión HTTP
    conexionEstablecida = http.begin(url);

    // Si la conexión se establece correctamente, se sale del bucle
    if (!conexionEstablecida)
    {
      // Si la conexión no se establece correctamente, se muestra un punto de espera que indica un intento fallido
      registrarLog("INFO", ".");
      
      // Incrementamos el contador de intentos
      intentos++;

      // Esperamos el tiempo de delay antes de intentar nuevamente
      delay(INTENTOS_DELAY_HTTP);
    }
  }

  if (!conexionEstablecida)
  {
    // Gestionamos el mensaje de error
    registrarLog("ERROR", "No se pudo establecer conexión HTTP para acceder a la web: " + url);
  }

  // Devolvemos true si la conexión se establece correctamente
  return conexionEstablecida;
}