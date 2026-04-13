#include "Jandula_Commons.h"

/*******************************************************/
/**************** Variables globales *******************/
/*******************************************************/

// wifiSSID: sirve para almacenar el SSID de la red WiFi
String wifiSSID = "";

// wifiPassword: sirve para almacenar la contraseña de la red WiFi
String wifiPassword = "";

// urlFirebase: sirve para almacenar la URL de Firebase
String urlFirebase = "";

// clientId: sirve para almacenar el ID del cliente de Firebase
String clientId = "";

// macAddress: sirve para almacenar la dirección MAC del ESP32
String macAddress = "";

// ipAddress: sirve para almacenar la dirección IP del ESP32
String ipAddress = "";

// sistemaArchivosLittleFSAccesible: sirve para indicar si el sistema de archivos LittleFS es accesible
bool sistemaArchivosLittleFSAccesible = false;

// sdYFicheroConfiguracionAccesible: sirve para indicar si la tarjeta SD es accesible junto con el acceso al fichero de configuración
bool sdYFicheroConfiguracionAccesible = false;

// tokenJWT: sirve para almacenar el token JWT de Firebase
String tokenJWT = "";

// expiracionTokenJWT: sirve para almacenar la fecha de expiración del token JWT
unsigned long expiracionTokenJWT = 0;