#include "Jandula_Logging.h"

/*******************************************************/
/**************** Variables globales *******************/
/*******************************************************/

// serverWiFi: servidor WiFi para el logging
WiFiServer serverWiFi(80);

// logBuffer: buffer circular de logs
char logBuffer[MAX_LOGS][LOG_LINE_SIZE];

// logIndex: índice del buffer de logs
int logIndex = 0;

/*****************************************************/
/******* Funciones relacionadas con el logging *******/
/*****************************************************/

/**
 * Inicializa el logging
 */
void inicializarLogging()
{
  serverWiFi.begin();
}

/**
 * Registra una línea de log
 */
 void registrarLog(const String& mensaje)
 {
   // Obtenemos la marca temporal del log
   String timestamp = obtenerMarcaTemporalLog();
 
   // Creamos la línea de log en el buffer seguro
   snprintf(logBuffer[logIndex], LOG_LINE_SIZE, "%s %s", timestamp.c_str(), mensaje.c_str());
 
   // Mostramos la línea de log en el Serial
   Serial.println(logBuffer[logIndex]);

   // Incrementamos el índice del buffer de logs
   logIndex = (logIndex + 1) % MAX_LOGS;
 }

/**
 * Comprobamos si hay cliente y enviamos los logs
 */
void enviarLogsWiFi()
{
  // Esperamos a que haya un cliente disponible
  WiFiClient cliente = serverWiFi.available();

  // Si hay un cliente disponible, enviamos los logs al cliente
  if (cliente)
  {
    // Enviamos los logs al cliente
    enviarLogsWiFiCliente(cliente);
  }
}

/**
 * Envía los logs a un cliente concreto
 */
void enviarLogsWiFiCliente(WiFiClient& cliente)
{
  // Inicializamos el timeout
  unsigned long timeout = millis();

  // Esperamos a que haya un cliente disponible
  while (!cliente.available() && millis() - timeout < 100)
  {
    // Esperamos 1 milisegundo
    delay(1);
  }

  // Leemos la petición HTTP (solo la primera línea)
  while (cliente.available())
  {
    // Leemos el carácter del cliente
    if (cliente.read() == '\n') break;
  }

  // Enviamos las cabeceras HTTP correctas
  cliente.print("HTTP/1.1 200 OK\r\n");
  cliente.print("Content-Type: text/plain\r\n");
  cliente.print("Connection: close\r\n");
  cliente.print("\r\n");

  // Enviamos los logs (orden correcto del buffer circular)
  for (int i = 0; i < MAX_LOGS; i++)
  {
    // Calculamos el índice del buffer de logs
    int idx = (logIndex + i) % MAX_LOGS;

    // Si la línea no está vacía, enviamos la línea
    if (logBuffer[idx][0] != '\0')
    {
      // Enviamos la línea al cliente
      cliente.println(logBuffer[idx]);
    }
  }

  // Esperamos 1 milisegundo
  delay(1);

  // Cerramos la conexión con el cliente
  cliente.stop();
}