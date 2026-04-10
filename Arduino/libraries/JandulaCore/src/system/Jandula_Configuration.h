#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// SD: sirve para manejar tarjetas SD
#include <SD.h>

// LittleFS: sirve para manejar el sistema de archivos en el ESP32
#include <LittleFS.h>

// FS: sirve para manejar el sistema de archivos
#include <FS.h>

// SPI: sirve para comunicarse con dispositivos externos como tarjetas SD, displays, etc.
#include <SPI.h>

// Jandula_Logging: biblioteca para manejar los logs
#include <Jandula_Logging.h>

/*******************************************************/
/*** Constantes (Propiedades fichero config y pines) ***/
/*******************************************************/

// RUTA_FICHERO_CONFIGURACION: ruta del fichero de configuración
#define RUTA_FICHERO_CONFIGURACION "/configuraciones.txt"

// PROPIEDAD_WIFI_SSID: propiedad del SSID
#define PROPIEDAD_WIFI_SSID "WIFI_SSID"

// PROPIEDAD_WIFI_PASSWORD: propiedad de la contraseña
#define PROPIEDAD_WIFI_PASSWORD "WIFI_PASSWORD"

// PROPIEDAD_URL_FIREBASE: propiedad de la URL de Firebase
#define PROPIEDAD_URL_FIREBASE "URL_FIREBASE"

// PROPIEDAD_CLIENT_ID: propiedad del ID del cliente de Firebase
#define PROPIEDAD_CLIENT_ID "CLIENT_ID"

// PROPIEDAD_WIFI_SSID_LENGTH: longitud de la propiedad del SSID
#define PROPIEDAD_WIFI_SSID_LENGTH strlen(PROPIEDAD_WIFI_SSID)

// PROPIEDAD_WIFI_PASSWORD_LENGTH: longitud de la propiedad de la contraseña
#define PROPIEDAD_WIFI_PASSWORD_LENGTH strlen(PROPIEDAD_WIFI_PASSWORD)

// PROPIEDAD_URL_FIREBASE_LENGTH: longitud de la propiedad de la URL de Firebase
#define PROPIEDAD_URL_FIREBASE_LENGTH strlen(PROPIEDAD_URL_FIREBASE)

// PROPIEDAD_CLIENT_ID_LENGTH: longitud de la propiedad del ID del cliente de Firebase
#define PROPIEDAD_CLIENT_ID_LENGTH strlen(PROPIEDAD_CLIENT_ID)

// SD_CARD_PIN_MOSI: pin para la salida de datos de la tarjeta SD
#define SD_CARD_PIN_MOSI 23

// SD_CARD_PIN_MISO: pin para la entrada de datos de la tarjeta SD
#define SD_CARD_PIN_MISO 19

// SD_CARD_PIN_CLOCK: pin para el reloj de la tarjeta SD
#define SD_CARD_PIN_CLOCK 18

// SD_CARD_PIN_CHIP_SELECT: pin para el chip select de la tarjeta SD
#define SD_CARD_PIN_CHIP_SELECT 5

/************************************************/
/***************** Variables ********************/
/************************************************/

// sistemaArchivosLittleFSAccesible: sirve para indicar si el sistema de archivos LittleFS es accesible
extern bool sistemaArchivosLittleFSAccesible;

// tarjetaSDAccesible: sirve para indicar si la tarjeta SD es accesible
extern bool tarjetaSDAccesible;

/*******************************************************/
/************* Obtención de la configuración ***********/
/*******************************************************/

/**
 * Inicializa la configuración
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool inicializarConfiguracionBase();

/**
 * Valida si la conexión a LittleFS es accesible
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool validarSiConexionLittleFSEsAccesible();

/**
 * Valida si la tarjeta SD es accesible junto con un fichero de configuración accesible
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool validarSiSDCardYFicheroConfiguracionAccesible();

/**
 * Compara y copia un archivo del sistema de archivos LittleFS a la tarjeta SD
 * 
 * @return void
 */
void compararYCopiarFicherosSDyLittleFS();
 
/**
 * Compara y copia un fichero del sistema de archivos LittleFS a la tarjeta SD
 * 
 * @param estampaTiempoLocalFicheroLittleFS: timestamp de modificación del fichero en el sistema de archivos LittleFS
 * @param estampaTiempoFicheroSD: timestamp de modificación del fichero en la tarjeta SD
 * @return void
 */
void compararTimeStampsYcopiarSiFicherosSDyLittleFSSonDiferentes(unsigned long estampaTiempoLocalFicheroLittleFS, unsigned long estampaTiempoFicheroSD);
 
/**
 * Copia un fichero de la tarjeta SD al sistema de archivos LittleFS
 * 
 * @return void
 */
void copiarFicheroDeSDaLittleFS();
 
/**
 * Escribe el timestamp de modificación de un fichero de configuración en el sistema de archivos LittleFS
 * 
 * @param timestamp: timestamp de modificación del fichero de configuración
 * @return void
 */
void sobreescribirEstampaTiempoEnFichero(unsigned long timestamp);
 
/**
 * Obtiene el timestamp de modificación de un fichero de configuración en el sistema de archivos LittleFS
 * 
 * @return timestamp: timestamp de modificación del fichero de configuración
 */
unsigned long obtenerTimestampFicheroConfiguracionLittleFS();
 
/**
 * Obtiene la fecha y hora formateada desde un timestamp
 * 
 * @param timestamp: timestamp
 * @return fechaYHoraFormateada: fecha y hora formateada
 */
String obtenerFechaYHoraDesdeTimestamp(unsigned long timestamp);

/*******************************************************/
/********* Parseo de fichero de configuración **********/
/*******************************************************/

/**
 * Carga la configuración de la biblioteca Jandula Base desde el archivo de configuración
 *
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
 bool parseaFicheroConfiguracionBase();

 /**
  * Valida si todos los campos del fichero de configuración de la biblioteca Jandula Base están rellenos
  * 
  * @return bool: true si se encontró un error, false si no se encontró ningún error
  */
 bool parseaFicheroConfiguracionBaseValidarCamposRellenos();