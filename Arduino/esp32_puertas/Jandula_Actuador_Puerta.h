#pragma once

// Librería común
#include <stdlib.h>

// FS: sirve para manejar el sistema de archivos
#include <FS.h>

// LittleFS: sirve para manejar el sistema de archivos en el ESP32
#include <LittleFS.h>

// Jandula_HTTP: envío de peticiones HTTP
#include <Jandula_Manager.h>

// Jandula_Commons: constantes y variables globales comunes a todos los ficheros
#include <Jandula_Commons.h>

/************************************************/
/************ Estructuras de datos **************/
/************************************************/

/**
 * Estructura de datos para la respuesta de la API de actualización de estado de un actuador
 * 
 * @param accionId: ID de la acción pendiente
 * @param orden: Orden de la acción pendiente
 */
struct AccionPendiente
{
  long accionId;
  String orden;
  bool hayAccion;
};

/*****************************************************/
/**** Propiedades del fichero de configuración *******/
/*****************************************************/

// PROPIEDAD_URL_VALIDAR_ACCION_PENDIENTE: propiedad de la URL de validación de acción pendiente
#define PROPIEDAD_URL_VALIDAR_ACCION_PENDIENTE "URL_VALIDAR_ACCION_PENDIENTE"

// PROPIEDAD_URL_VALIDAR_ACCION_PENDIENTE_LENGTH: longitud de la propiedad de la URL de validación de acción pendiente
#define PROPIEDAD_URL_VALIDAR_ACCION_PENDIENTE_LENGTH strlen(PROPIEDAD_URL_VALIDAR_ACCION_PENDIENTE)

// PROPIEDAD_URL_AVISO_SERVIDOR_ACCION_ESTADO: propiedad de la URL de aviso al servidor de la acción establecida
#define PROPIEDAD_URL_AVISO_SERVIDOR_ACCION_ESTADO "URL_AVISO_SERVIDOR_ACCION_ESTADO"

// PROPIEDAD_URL_AVISO_SERVIDOR_ACCION_ESTADO_LENGTH: longitud de la propiedad de la URL de aviso al servidor de la acción establecida
#define PROPIEDAD_URL_AVISO_SERVIDOR_ACCION_ESTADO_LENGTH strlen(PROPIEDAD_URL_AVISO_SERVIDOR_ACCION_ESTADO)

/************************************************/
/***************** Constantes *******************/
/************************************************/

// Tiempo de apertura de la puerta en milisegundos
#define TIEMPO_APERTURA_PUERTA_MS 4000

// Tiempo de espera máxima de peticiones para actuador puerta
#define TIME_PETICIONES_HTTP_ACTUADOR_PUERTA 20000

/************************************************/
/************ Pines para la puerta **************/
/************************************************/

// Pin del relé de la puerta
#define RELE_PUERTA_PIN 13

/************************************************/
/************ Variables globales ****************/
/************************************************/

// URL de validación de acción pendiente
extern String urlValidacionAccionPendiente;

// URL de aviso al servidor de la apertura de la puerta
extern String urlAvisoServidorAccionEstado;

/************************************************/
/**************** Funciones *********************/
/************************************************/

/**
 * Función que realiza el setup del sistema
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool setupSistema();

/**
 * Carga la configuración desde el fichero de configuración de la biblioteca Jandula Actuador Puerta y la valida
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool parseaFicheroConfiguracionJandulaActuadorPuerta();

/**
 * Valida si todos los campos del fichero de configuración de la biblioteca Jandula Actuador Puerta están rellenos
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool parseaFicheroConfiguracionJandulaActuadorPuertaValidarCamposRellenos();

/**
 * Función que realiza el bucle principal del sistema
 * 
 * @return void
 */
void loopSistema();

/**
 * Valida si hay una acción pendiente
 * 
 * @return AccionPendiente: Estructura de datos AccionPendiente
 */
AccionPendiente validarSiHayAccionPendiente();

/**
 * Parsear la respuesta de la API de validación de acción pendiente
 * 
 * @param bodyResponse: Cuerpo de la respuesta de la API de validación de acción pendiente
 * @return AccionPendiente: Estructura de datos AccionPendiente
 */
AccionPendiente validarSiHayAccionPendienteParsearRespuesta(const String& bodyResponse);

/**
 * Gestiona la apertura de la puerta en base a la estructura de datos AccionPendiente
 * 
 * @param accionPendiente: Estructura de datos AccionPendiente
 * @return void
 */
void gestionarAperturaPuerta(AccionPendiente accionPendiente);

/**
 * Gestiona el relé de la puerta
 * 
 * @return void
 */
void gestionarAperturaPuertaRele();

/**
 * Gestiona la acción estado realizada y avisa al servidor
 * 
 * @param accionId: ID de la acción pendiente
 * @return void
 */
void gestionarAccionEstadoRealizadaAvisoServidor(const long accionId);