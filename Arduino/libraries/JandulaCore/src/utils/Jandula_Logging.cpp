#include "Jandula_Logging.h"

/*******************************************************/
/**************** Variables globales *******************/
/*******************************************************/

// webServer: servidor HTTP para el logging
WebServer webServer(DEBUG_PORT);

// logBuffer: buffer circular de logs
char logBuffer[MAX_LOGS][LOG_LINE_SIZE];

// logIndex: índice del buffer de logs
int logIndex = 0;

// HTML_HEADER: cabecera HTML común a todas las páginas
const char* HTML_HEADER = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
  <title>ESP32 DEBUG</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  
  <style>
  body {
    margin: 0;
    font-family: Arial;
    background: #111;
    color: #eee;
  }
  
  /* 🔥 MENU HORIZONTAL */
  .navbar {
    display: flex;
    background: #222;
    padding: 10px;
    justify-content: space-around;
  }
  
  .navbar a {
    color: white;
    text-decoration: none;
    padding: 10px 15px;
    border-radius: 6px;
    background: #2c7be5;
  }
  
  .navbar a.danger {
    background: #d9534f;
  }
  
  /* CONTENIDO */
  .container {
    padding: 20px;
    text-align: center;
  }
  
  /* CARDS */
  .card {
    background: #222;
    padding: 15px;
    margin: 10px;
    border-radius: 10px;
  }
  
  .ok { color: #00ff88; }
  .fail { color: #ff4444; }
  
  /* LOGS */
  pre {
    background: #000;
    padding: 10px;
    height: 75vh;
    overflow-y: scroll;
    text-align: left;
  }
  </style>
  
  </head>
  <body>
  
  <div class="navbar">
    <a href="/">Inicio</a>
    <a href="/status">Estado</a>
    <a href="/logs">Logs</a>
    <a href="/reboot" class="danger">Reboot</a>
  </div>
  
  <div class="container">
  )rawliteral";

const char* HTML_FOOTER = R"rawliteral(
  </div>
  </body>
  </html>
  )rawliteral";

/*****************************************************/
/******* Funciones relacionadas con el logging *******/
/*****************************************************/

/**
 * Inicializa el logging
 */
void inicializarLogging()
{  
  // Configuramos el modo WiFi en AP_STA que significa punto de acceso y cliente
  WiFi.mode(WIFI_AP_STA);
  
  // Conexión a red del instituto
  WiFi.softAP(DEBUG_AP_SSID, DEBUG_AP_PASSWORD);
  
  // Obtenemos la dirección MAC de la tarjeta WiFi
  macAddress = WiFi.macAddress();

  // Rutas del servidor HTTP
  webServer.on("/", handleIndex);
  webServer.on("/status", handleStatus);
  webServer.on("/logs", handleLogs);
  webServer.on("/reboot", handleReboot);

  // Iniciamos el servidor HTTP
  webServer.begin();

  // Mostramos la dirección IP del AP
  registrarLog("INFO: Dirección IP del AP: " + WiFi.softAPIP().toString());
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
 * Gestionamos el logging y la reconexión WiFi automática
 */
void loopLogging()
{
  // Gestionamos las peticiones HTTP
  webServer.handleClient();
}

/*******************************************************/
/********************* Handlers HTTP *******************/
/*******************************************************/

/**
 * Gestionamos la raíz del servidor HTTP
 */
void handleIndex()
{
  // Inicializamos el contenido HTML
  String html = HTML_HEADER;

  // Añadimos el header HTML
  html += "<h2>ESP32 DEBUG</h2>";
  html += "<p>Panel principal</p>";

  // Añadimos el footer HTML
  html += HTML_FOOTER;

  // Enviamos el contenido HTML
  webServer.send(200, "text/html", html);
}

/**
 * Gestionamos el envío de logs
 */
void handleLogs()
{
  // Inicializamos el contenido HTML
  String html = HTML_HEADER;

  // Añadimos el script para recargar la página cada 3 segundos
  html += R"rawliteral(
    <script>
      setTimeout(function(){
        location.reload();
      }, 3000);
    </script>
)rawliteral";

  // Añadimos el título de los logs
  html += "<h2>Logs</h2>";
  html += "<pre>";

  // Mostramos los logs
  for (int i = 0; i < MAX_LOGS; i++)
  {
    // Calculamos el índice del buffer de logs
    int idx = (logIndex + i) % MAX_LOGS;

    // Si la línea no está vacía, mostramos la línea
    if (strlen(logBuffer[idx]) > 0)
    {
      // Mostramos la línea en el contenido HTML
      html += logBuffer[idx];
      html += "\n";
    }
  }

  // Cerramos el pre
  html += "</pre>";

  // Añadimos el footer HTML
  html += HTML_FOOTER;

  // Enviamos el contenido HTML
  webServer.send(200, "text/html", html);
}

/**
 * Gestionamos el estado del ESP32
 */
void handleStatus()
{
  // Inicializamos el contenido HTML
  String html = HTML_HEADER;

  /*****************************************************/
  /********************* SISTEMA ***********************/
  /*****************************************************/

  html += "<h2>Estado del sistema</h2>";
  html += "<div class='card'>";

  html += "<p>WiFi: ";
  html += (WiFi.status() == WL_CONNECTED) ? "<span class='ok'>OK</span>" : "<span class='fail'>FAIL</span>";
  html += "</p>";

  html += "<p>IP: " + WiFi.localIP().toString() + "</p>";
  html += "<p>RSSI: " + String(WiFi.RSSI()) + "</p>";
  html += "<p>Uptime: " + String(millis() / 1000) + " s</p>";

  html += "</div>";

  /*****************************************************/
  /****************** CONFIGURACIÓN ********************/
  /*****************************************************/

  html += "<h2>Configuraci&oacute;n</h2>";
  html += "<div class='card'>";

  html += "<p><b>SSID:</b> " + wifiSSID + "</p>";
  html += "<p><b>Password:</b> " + wifiPassword + "</p>";
  html += "<p><b>Firebase URL:</b> " + urlFirebase + "</p>";
  html += "<p><b>Client ID:</b> " + clientId + "</p>";
  html += "<p><b>MAC:</b> " + macAddress + "</p>";
  html += "<p><b>IP:</b> " + ipAddress + "</p>";

  html += "<p><b>LittleFS:</b> ";
  html += sistemaArchivosLittleFSAccesible ? "<span class='ok'>OK</span>" : "<span class='fail'>FAIL</span>";
  html += "</p>";

  html += "<p><b>SD + Config:</b> ";
  html += sdYFicheroConfiguracionAccesible ? "<span class='ok'>OK</span>" : "<span class='fail'>FAIL</span>";
  html += "</p>";

  html += "</div>";

  /*****************************************************/
  /********************* TOKEN JWT *********************/
  /*****************************************************/

  html += "<h2>Token JWT</h2>";
  html += "<div class='card'>";
  html += "<p><b>Token:</b> " + tokenJWT + "</p>";
  html += "<p><b>Expiración:</b> " + String(expiracionTokenJWT) + "</p>";
  html += "</div>";

  /*****************************************************/
  /********************* FOOTER ************************/
  /*****************************************************/

  html += HTML_FOOTER;

  // Enviamos el contenido HTML
  webServer.send(200, "text/html", html);
 }

/**
 * Gestionamos el reinicio del ESP32
 */
void handleReboot()
{
  String html = HTML_HEADER;
 
  html += "<h2>Reiniciando dispositivo</h2>";
  html += "<div class='card'>";
  html += "<p>El ESP32 se va a reiniciar en 1 segundo...</p>";
  html += "</div>";

  html += HTML_FOOTER;

  // Enviamos la respuesta HTTP
  webServer.send(200, "text/html", html);

  // Esperamos 1 segundo
  delay(1000);
 
  // Reiniciamos el ESP32
  ESP.restart();
}