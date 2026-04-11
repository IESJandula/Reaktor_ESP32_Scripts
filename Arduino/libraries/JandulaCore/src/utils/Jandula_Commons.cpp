#include "Jandula_Commons.h"

/*******************************************************/
/**************** Variables globales *******************/
/*******************************************************/

// macAddress: sirve para almacenar la dirección MAC del ESP32
String macAddress = "";

// wifiSSID: sirve para almacenar el SSID de la red WiFi
String wifiSSID = "";

// wifiPassword: sirve para almacenar la contraseña de la red WiFi
String wifiPassword = "";

// urlFirebase: sirve para almacenar la URL de Firebase
String urlFirebase = "";

// clientId: sirve para almacenar el ID del cliente de Firebase
String clientId = "";

// sistemaArchivosLittleFSAccesible: sirve para indicar si el sistema de archivos LittleFS es accesible
bool sistemaArchivosLittleFSAccesible = false;

// sdYFicheroConfiguracionAccesible: sirve para indicar si la tarjeta SD es accesible junto con el acceso al fichero de configuración
bool sdYFicheroConfiguracionAccesible = false;