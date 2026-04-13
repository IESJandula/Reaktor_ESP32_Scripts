#include "Jandula_Actuador_Puerta.h"

/*******************************************************/
/****************** Variables globales *****************/
/*******************************************************/

// urlValidacionAccionPendiente: URL de validación de acción pendiente
String urlValidacionAccionPendiente = "";

// urlAvisoServidorAccionEstado: URL de aviso al servidor de la acción establecida
String urlAvisoServidorAccionEstado = "";

/***************************************************************************/
/****** Inicialización de los componentes del actuador de la puerta ********/
/***************************************************************************/

/**
 * Función que realiza el setup del sistema
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool setupSistema()
{
  // Inicializamos la biblioteca Jandula Base
  bool errorEncontrado = setupJandulaBase();
 
  // Si no hay ningún error general ...
  if (!errorEncontrado)
  {
    // Cargamos la configuración desde el fichero de configuración de la biblioteca Jandula Actuador Puerta y la validamos
    errorEncontrado = parseaFicheroConfiguracionJandulaActuadorPuerta() && parseaFicheroConfiguracionJandulaActuadorPuertaValidarCamposRellenos();
  }

  // Devolvemos el valor de error encontrado
  return errorEncontrado;
}

/*******************************************************/
/********* Parseo de fichero de configuración **********/
/*******************************************************/
 
/**
 * Carga la configuración desde el archivo de configuración de la biblioteca Jandula Actuador Puerta
 * 
 * @param configFilePath: ruta del archivo de configuración
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool parseaFicheroConfiguracionJandulaActuadorPuerta() 
{
   // Abrimos el fichero de configuración en modo lectura de LittleFS
   File ficheroConfiguracion = LittleFS.open(RUTA_FICHERO_CONFIGURACION, "r");
 
   // Leemos el fichero de configuración línea por línea
   while (ficheroConfiguracion.available())
   {
       // Leemos la línea del fichero de configuración y la procesamos
       String linea = ficheroConfiguracion.readStringUntil('\n');

       // Eliminamos los espacios en blanco al principio y al final de la línea
       linea.trim();

       // Si la línea comienza con la propiedad de la URL de actualización de estado de un actuador, se procesa
       if (linea.startsWith(PROPIEDAD_URL_VALIDAR_ACCION_PENDIENTE))
       {
           // Se asigna a la variable urlValidacionAccionPendiente
           urlValidacionAccionPendiente = linea.substring(PROPIEDAD_URL_VALIDAR_ACCION_PENDIENTE_LENGTH + 1);
           urlValidacionAccionPendiente.trim();
       }
       // Si la línea comienza con la propiedad de la URL de aviso al servidor de la acción establecida, se procesa
       else if (linea.startsWith(PROPIEDAD_URL_AVISO_SERVIDOR_ACCION_ESTADO))
       {
           // Se asigna a la variable urlAvisoServidorAccionEstado
           urlAvisoServidorAccionEstado = linea.substring(PROPIEDAD_URL_AVISO_SERVIDOR_ACCION_ESTADO_LENGTH + 1);
           urlAvisoServidorAccionEstado.trim();
       }
   }

   // Cerramos el fichero de configuración en el sistema de archivos LittleFS
   ficheroConfiguracion.close();

   // Validamos si todos los campos del fichero de configuración en el sistema de archivos LittleFS están rellenos
   return parseaFicheroConfiguracionJandulaActuadorPuertaValidarCamposRellenos();
}
 
/**
 * Valida si todos los campos del fichero de configuración de la biblioteca Jandula Actuador Puerta están rellenos
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool parseaFicheroConfiguracionJandulaActuadorPuertaValidarCamposRellenos()
{
    // Inicializamos el valor de error encontrado
    bool errorEncontrado = false;

    // Creamos un String para almacenar el error encontrado
    String errorString = "Vacíos: ";

    // Si la URL de validación de acción pendiente no está rellena ...
    if (urlValidacionAccionPendiente.length() == 0)
    {
        // Almacenamos el error encontrado
        errorEncontrado = true;

        // Añadimos el error encontrado al String de errores
        errorString += "URL validación acción pendiente ";
    }

    // Si la URL de aviso al servidor de la acción establecida no está rellena ...
    if (urlAvisoServidorAccionEstado.length() == 0)
    {
        // Almacenamos el error encontrado
        errorEncontrado = true;
     
        // Añadimos el error encontrado al String de errores
        errorString += "URL aviso servidor acción estado ";
    }

    // Si se encontró algún error ...
    if (errorEncontrado)
    {
        // ... mostramos un mensaje de error
        registrarLog("FATAL: " + errorString);
    }

    // Devolvemos el valor de error encontrado
    return errorEncontrado;
 }

/*************************************************/
/** Funciones propias del loop del sistema *******/
/*************************************************/

/**
 * Función que realiza el bucle principal del sistema
 * 
 * @return void
 */
void loopSistema()
{
    // Validamos si hay acción pendiente
    AccionPendiente accionPendiente = validarSiHayAccionPendiente();

    // Gestionamos la apertura de la puerta si hay una acción pendiente
    gestionarAperturaPuerta(accionPendiente);
}

/**
 * Valida si hay una acción pendiente
 * 
 * @return AccionPendiente: Estructura de datos AccionPendiente
 */
AccionPendiente validarSiHayAccionPendiente()
{
    // Mostramos un mensaje de inicio de la función
    registrarLog(F("INFO: Validando si hay una acción pendiente"));

    // Inicializamos la estructura de datos AccionPendiente
    AccionPendiente accionPendiente;
    accionPendiente.accionId  = 0;
    accionPendiente.orden     = "";
    accionPendiente.hayAccion = false;

    // Antes de actualizar el estado de un actuador, obtenemos el token JWT
    obtenerTokenJWT();

    // Inicializamos el cliente HTTP
    HTTPClient httpValidacionAccionPendiente;
    httpValidacionAccionPendiente.setTimeout(TIME_PETICIONES_HTTP_ACTUADOR_PUERTA);

    // Inicializamos el dato de respuesta HTTP
    String httpResponseData = "";

    // Si se puede iniciar la conexión HTTP, se actualiza el estado del actuador
    if (iniciarConexionHTTPConReintentos(httpValidacionAccionPendiente, urlValidacionAccionPendiente))
    {
        // Añadimos el header de autorización
        httpValidacionAccionPendiente.addHeader("Authorization", "Bearer " + tokenJWT);

        // Añadimos el header de dirección IP y MAC del ESP32
        httpValidacionAccionPendiente.addHeader("ipAddress", ipAddress);
        httpValidacionAccionPendiente.addHeader("macAddress", macAddress);

        // Enviamos la petición
        int httpResponseCode = httpValidacionAccionPendiente.POST("");

        // Si la respuesta no está en el rango del 200 al 299, es incorrecta
        if (httpResponseCode < 200 || httpResponseCode >= 300)
        {
            // Gestionamos el mensaje de error
            registrarLog("ERROR: HTTP validación acción pendiente: " + String(httpResponseCode));
        }
        else
        {
            // Obtenemos el dato de respuesta HTTP
            String bodyResponse = httpValidacionAccionPendiente.getString();

            // Si el dato de respuesta HTTP es válido, se muestra el dato de respuesta HTTP
            if (bodyResponse.length() == 0)
            {
                // Gestionamos el mensaje de error
                registrarLog(F("ERROR: Respuesta vacía validación acción pendiente"));
            }
            else
            {
                // Ahora parsearemos el JSON de la respuesta
                accionPendiente = validarSiHayAccionPendienteParsearRespuesta(bodyResponse);
            }
        }
    }

    // Liberamos la memoria del cliente HTTP
    httpValidacionAccionPendiente.end();

    // Devolvemos la estructura de datos AccionPendiente
    return accionPendiente;
}

/**
 * Parsear la respuesta de la API de validación de acción pendiente
 * 
 * @param bodyResponse: Respuesta de la API de validación de acción pendiente
 * @return AccionPendiente: AccionPendiente
 */
AccionPendiente validarSiHayAccionPendienteParsearRespuesta(const String& bodyResponse)
{
    // Inicializamos la estructura de datos AccionPendiente
    AccionPendiente accionPendiente;
    accionPendiente.accionId  = 0;
    accionPendiente.orden     = "";
    accionPendiente.hayAccion = false;
  
    // Parseamos el JSON de la respuesta
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, bodyResponse);
  
    // Si hay un error al parsear el JSON, se muestra el error y se devuelve la estructura de datos AccionPendiente
    if (error) 
    {
      // Gestionamos el mensaje de error
      registrarLog("ERROR: Error parseo JSON: " + String(error.c_str()));
    }
    else
    {
        // Obtenemos el ID de la acción pendiente
        if (!doc["accionId"].isNull())
        {
            accionPendiente.accionId = doc["accionId"].as<long>();
        }

        // Obtenemos la orden de la acción pendiente
        if (!doc["orden"].isNull())
        {
            accionPendiente.orden = doc["orden"].as<String>();
        }

        // Si hay una acción pendiente, se asigna true a la variable hayAccion
        if (accionPendiente.accionId > 0)
        {
            accionPendiente.hayAccion = true;
        }
        else
        {
            // Mostramos un mensaje de éxito
            registrarLog(F("INFO: No hay una acción pendiente"));
        }
    }

    // Devolvemos la estructura de datos AccionPendiente
    return accionPendiente;
}

/**
 * Acciona el relé de la puerta
 * 
 * @param accionPendiente: Estructura de datos AccionPendiente
 * @return void
 */
void gestionarAperturaPuerta(AccionPendiente accionPendiente)
{
    // Si hay una acción pendiente, se gestiona la apertura de la puerta y 
    // se avisa al servidor del estado de la acción establecida
    if (accionPendiente.hayAccion)
    {
        // Gestionamos el relé de la puerta
        gestionarAperturaPuertaRele();

        // Avisa al servidor del estado de la acción
        gestionarAccionEstadoRealizadaAvisoServidor(accionPendiente.accionId);

        // Mostramos un mensaje de éxito
        registrarLog(F("INFO: Apertura de la puerta realizada"));
    }
}

/**
 * Gestiona la apertura de la puerta en base a la estructura de datos AccionPendiente
 * 
 * @param accionPendiente: Estructura de datos AccionPendiente
 * @return void
 */
void gestionarAperturaPuertaRele()
{
    // Activamos el relé
    digitalWrite(RELE_PUERTA_PIN, HIGH);

    // Esperamos el tiempo indicado
    delay(TIEMPO_APERTURA_PUERTA_MS);

    // Desactivamos el relé
    digitalWrite(RELE_PUERTA_PIN, LOW);
}

/**
 * Avisa al servidor de la apertura de la puerta
 * 
 * @param accionId: ID de la acción pendiente
 * @return void
 */
void gestionarAccionEstadoRealizadaAvisoServidor(const long accionId)
{
    // Antes de avisar al servidor de la apertura de la puerta, obtenemos el token JWT
    obtenerTokenJWT();

    // Inicializamos el cliente HTTP
    HTTPClient httpAvisoServidorAccionEstado;
    httpAvisoServidorAccionEstado.setTimeout(TIME_PETICIONES_HTTP_ACTUADOR_PUERTA);

    // Si se puede iniciar la conexión HTTP, se obtiene el token
    if (iniciarConexionHTTPConReintentos(httpAvisoServidorAccionEstado, urlAvisoServidorAccionEstado))
    {
        // Añadimos el header de autorización
        httpAvisoServidorAccionEstado.addHeader("Authorization", "Bearer " + tokenJWT);

        // Creamos un objeto JSON para el cuerpo de la petición
        DynamicJsonDocument doc(1024);
        doc["accionId"] = accionId;
        doc["estado"] = "finalizado_ok";
        doc["resultado"] = "Puerta abierta correctamente";

        String body;
        serializeJson(doc, body);

        // Añadimos el header de contenido
        httpAvisoServidorAccionEstado.addHeader("Content-Type", "application/json");

        // Realizamos la petición POST
        int httpResponseCode = httpAvisoServidorAccionEstado.POST(body);

        // Si la respuesta no está en el rango del 200 al 299, es incorrecta
        if (httpResponseCode < 200 || httpResponseCode >= 300)
        {
            // Gestionamos el mensaje de error
            registrarLog("ERROR: HTTP aviso servidor acción estado: " + String(httpResponseCode));
        }
    }

    // Liberamos la memoria del cliente HTTP
    httpAvisoServidorAccionEstado.end();
}