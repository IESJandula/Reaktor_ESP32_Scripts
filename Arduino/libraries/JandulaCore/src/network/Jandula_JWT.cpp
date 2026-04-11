#include "Jandula_JWT.h"

/*******************************************************/
/****************** Variables globales *****************/
/*******************************************************/

// tokenJWT: sirve para almacenar el token JWT de Firebase
String tokenJWT = "";

// expiracionTokenJWT: sirve para almacenar la fecha de expiración del token JWT
unsigned long expiracionTokenJWT = 0;

/*********************************************************************/
/******** Funciones relacionadas con el Token Firebase JWT ***********/
/*********************************************************************/

/**
 * Obtiene el token JWT válido de Firebase.
 * 
 * @return void
 * 
 * @note Si el token no existe o ha expirado, se solicita un nuevo token.
 * @note Si el token se obtiene correctamente, se actualiza el tiempo de expiración.
 * @note Si el token no se obtiene correctamente, se retorna un token vacío.
 * @note Si el token se obtiene correctamente, se retorna el token.
 * @note Si el token no se obtiene correctamente, se retorna un token vacío.
*/
void obtenerTokenJWT()
{
  // Si el token no existe o ha expirado, se solicita un nuevo token
  if (tokenJWT == "" || tokenJWTExpirado())
  {
    // Mostramos un mensaje de advertencia
    registrarLog(F("WARNING: Solicitando nuevo token JWT, inexistente o expirado"));

    // Obtenemos el token de Firebase
    obtenerTokenJWTInternal();

    // Si el token se obtiene correctamente, se actualiza el tiempo de expiración
    if (tokenJWT != "")
    {
      // Obtenemos la expiración del token
      obtenerExpiracionJWT();
    }
  }
}

/**
 * Verifica si el token JWT ha expirado.
 * 
 * @return true si el token ha expirado, false en caso contrario.
 * 
 * @note Si el token no tiene tiempo de expiración, se retorna true.
 * @note Si el token tiene tiempo de expiración y ha expirado, se retorna true.
 * @note Si el token tiene tiempo de expiración y no ha expirado, se retorna false.
*/
bool tokenJWTExpirado()
{
  bool expirado = false;

  time_t now;
  time(&now);

  // Se valida si el token ha expirado
  expirado = (expiracionTokenJWT == 0) || (now >= expiracionTokenJWT);

  // Si el token ha expirado, se muestra un mensaje de advertencia
  if (expirado)
  {
    registrarLog(F("WARNING: Token JWT expirado"));
  }

  // Devolvemos true si el token ha expirado, false en caso contrario
  return expirado;
}

/**
 * Obtiene el token JWT de Firebase.
 * 
 * @return void
 * 
 * @note Si el token no se obtiene correctamente, se muestra un mensaje de error
*/
void obtenerTokenJWTInternal()
{
  // Inicializamos la variable de token JWT
  tokenJWT = "";

  // Iniciamos la conexión HTTP
  HTTPClient httpJwt;
  httpJwt.setTimeout(MAXIMO_INTENTOS_HTTP);

  // Inicializamos el dato de respuesta HTTP
  String httpResponseData = "";

  // Si se puede iniciar la conexión HTTP, se obtiene el token
  if (iniciarConexionHTTPConReintentos(httpJwt, urlFirebase))
  {
    // Añadimos el encabezado de cliente
    httpJwt.addHeader("X-CLIENT-ID", clientId);

    // Realizamos la petición POST
    int httpResponseCode = httpJwt.POST("");

    // Si la respuesta no está en el rango del 200 al 299, es incorrecta
    if (httpResponseCode < 200 || httpResponseCode >= 300)
    {
      // Gestionamos el mensaje de error
      registrarLog("ERROR: HTTP obtener token JWT: " + String(httpResponseCode));
    }
    else
    {
      // Obtenemos el token de la respuesta
      httpResponseData = httpJwt.getString();

      // Si el token es vacío, se muestra un mensaje de advertencia
      if (httpResponseData.length() == 0)
      {
        // Gestionamos el mensaje de error
        registrarLog(F("ERROR: Respuesta vacía obtener token JWT"));
      }
      else
      {
        // Asignamos el token a la variable
        tokenJWT = httpResponseData;
      }
    }
  }

  // Cerramos la conexión HTTP
  httpJwt.end();
}

/**
 * Obtiene la expiración del token JWT.
 * 
 * @return void
 * 
 * @note Si el token no es válido, se retorna 0.
 * @note Si el token es válido, se retorna la expiración del token.
*/
void obtenerExpiracionJWT()
{
  // Inicializamos la variable de expiración del token
  expiracionTokenJWT = 0;

  // Obtenemos el payload del token por lo que tenemos que obtener el primer y segundo punto
  int firstDot = tokenJWT.indexOf('.');
  int secondDot = tokenJWT.indexOf('.', firstDot + 1);

  // Si el token no es válido, se devuelve 0
  if (firstDot < 0 || secondDot < 0)
  {
    // Gestionamos el mensaje de error
    registrarLog(F("ERROR: Token no válido expiración JWT"));
  }
  else
  {
    // Obtenemos el payload del token
    String payload = tokenJWT.substring(firstDot + 1, secondDot);

    // Base64URL nos obliga a reemplazar los caracteres '-' y '_' por '+' y '/'
    payload.replace('-', '+');
    payload.replace('_', '/');
    
    // Añadimos padding
    while (payload.length() % 4 != 0)
    {
      payload += '=';
    }
    
    // Obtenemos el tamaño del payload decodificado
    unsigned int decodedLen = decode_base64_length((const unsigned char*)payload.c_str());
    
    // Inicializamos el array de bytes del payload decodificado
    unsigned char decoded[decodedLen + 1];
    
    // Decodificamos el payload
    decode_base64((const unsigned char*)payload.c_str(), decoded);
    
    // Añadimos el carácter nulo al final del array de bytes del payload decodificado
    decoded[decodedLen] = '\0';
    
    // Obtenemos el payload decodificado
    String decodedPayload = String((char*)decoded);

    // Deserializamos el payload
    StaticJsonDocument<512> doc;
    deserializeJson(doc, decodedPayload);

    // Obtenemos la expiración del token JWT
    expiracionTokenJWT = doc["exp"];
  }
}