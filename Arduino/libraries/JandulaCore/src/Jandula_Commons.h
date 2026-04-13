#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

/*******************************************************/
/********************* Constantes **********************/
/*******************************************************/

// Tiempo de peticiones HTTP: tiempo de espera para las peticiones HTTP en milisegundos
#define MAXIMO_INTENTOS_HTTP 20000

// RUTA_FICHERO_CONFIGURACION: ruta del fichero de configuración
#define RUTA_FICHERO_CONFIGURACION "/configuraciones.txt"

/*******************************************************/
/**************** Variables globales *******************/
/*******************************************************/

// wifiSSID: sirve para almacenar el SSID de la red WiFi
extern String wifiSSID;

// wifiPassword: sirve para almacenar la contraseña de la red WiFi
extern String wifiPassword;

// urlFirebase: sirve para almacenar la URL de Firebase
extern String urlFirebase;

// clientId: sirve para almacenar el ID del cliente de Firebase
extern String clientId;

// macAddress: sirve para almacenar la dirección MAC del ESP32
extern String macAddress;

// ipAddress: sirve para almacenar la dirección IP del ESP32
extern String ipAddress;

// sistemaArchivosLittleFSAccesible: sirve para indicar si el sistema de archivos LittleFS es accesible
extern bool sistemaArchivosLittleFSAccesible;

// sdYFicheroConfiguracionAccesible: sirve para indicar si la tarjeta SD es accesible junto con el acceso al fichero de configuración
extern bool sdYFicheroConfiguracionAccesible;

// tokenJWT: sirve para almacenar el token JWT de Firebase
extern String tokenJWT;

// expiracionTokenJWT: sirve para almacenar la fecha de expiración del token JWT
extern unsigned long expiracionTokenJWT;