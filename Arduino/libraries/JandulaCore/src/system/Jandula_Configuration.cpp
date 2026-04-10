#include "Jandula_Configuration.h"

/*******************************************************/
/****************** Variables globales *****************/
/*******************************************************/

// sistemaArchivosLittleFSInicializado: sirve para indicar si el sistema de archivos LittleFS está inicializado
bool sistemaArchivosLittleFSAccesible = false;

// sdYFicheroConfiguracionAccesible: sirve para indicar si la tarjeta SD es accesible junto con el acceso al fichero de configuración
bool sdYFicheroConfiguracionAccesible = false;

/*******************************************************/
/*********************** Funciones *********************/
/*******************************************************/

/**
 * Inicializa la configuración base
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool inicializarConfiguracionBase()
{
  // Validamos si la conexión a LittleFS es accesible
  bool errorEncontrado = validarSiConexionLittleFSEsAccesible();

  // Si no se encontró ningún error mientras se validó la conexión a LittleFS
  if (!errorEncontrado)
  {
    // Validamos si la tarjeta SD es accesible junto con un fichero de configuración accesible
    errorEncontrado = validarSiSDCardYFicheroConfiguracionAccesible() ;
  }

  // Si no se encontró ningún error mientras se validó la tarjeta SD
  if (!errorEncontrado)
  {
    // Si la tarjeta SD y su fichero de configuración son accesibles ...
    if (sdYFicheroConfiguracionAccesible)
    {
      // ... procedemos a la comparación y copia de los archivos
      compararYCopiarFicherosSDyLittleFS();
    }
  }
  
  // Si no se encontró ningún error mientras se comparó y copió los archivos
  if (!errorEncontrado)
  {
    // Cargamos la configuración desde el archivo de configuración
    errorEncontrado = parseaFicheroConfiguracionBase();
  }

  // Devolvemos el valor de error encontrado
  return errorEncontrado;
}

/**
 * Valida si la conexión a LittleFS es accesible
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool validarSiConexionLittleFSEsAccesible()
{
  // Inicializamos el valor de error encontrado
  bool errorEncontrado = false;

  // Mostramos el mensaje de inicio de validación del sistema de archivos LittleFS
  registrarLog("INFO", "Comenzando la validación del sistema de archivos LittleFS");

  // Validamos si el sistema de archivos LittleFS es accesible
  sistemaArchivosLittleFSAccesible = LittleFS.begin();

  // Si no es accesible el sistema de archivos LittleFS ...
  if (!sistemaArchivosLittleFSAccesible)
  {
    // Intentamos formatear y montar el sistema de archivos LittleFS
    sistemaArchivosLittleFSAccesible = LittleFS.begin(true);

    // Si no es accesible el sistema de archivos LittleFS ...
    if (!sistemaArchivosLittleFSAccesible)
    {
      // Almacenamos el error encontrado
      errorEncontrado = true;

      // Mostramos un mensaje de error
      registrarLog("FATAL", "No se ha podido formatear y montar el sistema de archivos LittleFS");
    }
    else
    {
      // Mostramos un mensaje de información
      registrarLog("INFO", "El sistema de archivos LittleFS se ha formateado y montado correctamente");
    }
  }

  // Devolvemos el valor de error encontrado
  return errorEncontrado;
}

/**
 * Valida si la tarjeta SD es accesible
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
 bool validarSiSDCardYFicheroConfiguracionAccesible()
 {
  // Inicializamos el valor de error encontrado
  bool errorEncontrado = false;

  // Inicializamos la SPI que es la interfaz de comunicación con la tarjeta SD para validar si es accesible
  // SD_CARD_PIN_CLOCK: pin para el reloj de la tarjeta SD
  // SD_CARD_PIN_MISO: pin para la entrada de datos de la tarjeta SD
  // SD_CARD_PIN_MOSI: pin para la salida de datos de la tarjeta SD
  // SD_CARD_PIN_CHIP_SELECT: pin para el chip select de la tarjeta SD
  SPI.begin(SD_CARD_PIN_CLOCK, SD_CARD_PIN_MISO, SD_CARD_PIN_MOSI, SD_CARD_PIN_CHIP_SELECT);
 
  // Validamos si la tarjeta SD es accesible
  sdYFicheroConfiguracionAccesible = SD.begin(SD_CARD_PIN_CHIP_SELECT);

  // Si la tarjeta SD no es accesible ...
  if (sdYFicheroConfiguracionAccesible)
  {
    // Validamos si el fichero de configuración existe
    sdYFicheroConfiguracionAccesible = SD.exists(RUTA_FICHERO_CONFIGURACION);

    // Si el fichero de configuración no es accesible ...
    if (!sdYFicheroConfiguracionAccesible)
    {
      // Almacenamos el error encontrado
      errorEncontrado = true;

      // Mostramos un mensaje de error
      registrarLog("FATAL", "El fichero de configuración de la tarjeta SD no es accesible");
    }
  }

  // Devolvemos el valor de error encontrado
  return errorEncontrado;
}
 
/**
 * Compara y copia un fichero del sistema de archivos LittleFS a la tarjeta SD
 * 
 * @return void
 */
void compararYCopiarFicherosSDyLittleFS()
{
  // Validamos si el fichero existe en el sistema de archivos LittleFS
  bool ficheroLocalLitleFSEncontrado = LittleFS.exists(RUTA_FICHERO_CONFIGURACION);
  
  // Mostramos si el fichero de configuración existe en el sistema de archivos LittleFS y en la tarjeta SD
  String ficheroLittleYsdEncontrados = "fichero de configuración en LittleFS encontrado?: " + String(ficheroLocalLitleFSEncontrado) + ", fichero de configuración en la tarjeta SD encontrado?: " + String(sdYFicheroConfiguracionAccesible) ;
  registrarLog("INFO", ficheroLittleYsdEncontrados);

  // Si el fichero local existe y el fichero en la tarjeta SD existe ...
  if (ficheroLocalLitleFSEncontrado && sdYFicheroConfiguracionAccesible)
  {
    // Abrimos ambos ficheros de la tarjeta SD para comparar los timestamps de modificación
    File ficheroSD = SD.open(RUTA_FICHERO_CONFIGURACION, "r");

    // Obtenemos los timestamps de modificación para ambos ficheros
    unsigned long estampaTiempoLocalFicheroLittleFS = obtenerTimestampFicheroConfiguracionLittleFS();
    unsigned long estampaTiempoFicheroSD            = ficheroSD.getLastWrite();

    // Cerramos el fichero de configuración de la tarjeta SD
    ficheroSD.close();

    // Si los timestamps de modificación son diferentes, comparamos y copiamos el fichero de configuración de la tarjeta SD al sistema de archivos LittleFS
    compararTimeStampsYcopiarSiFicherosSDyLittleFSSonDiferentes(estampaTiempoLocalFicheroLittleFS, estampaTiempoFicheroSD);
  }
  else if (sdYFicheroConfiguracionAccesible)
  {
    // Si el fichero de configuración en la tarjeta SD existe, ...
    // ... copiamos el fichero de configuración de la tarjeta SD al sistema de archivos LittleFS
    copiarFicheroDeSDaLittleFS();
    
    // Mostramos el timestamp de modificación del fichero de configuración en la tarjeta SD
    registrarLog("INFO", "Nueva estampa de tiempo del fichero de configuración en la tarjeta SD guardada");
  }
}

/**
 * Obtiene el timestamp de modificación de un fichero de configuración en el sistema de archivos LittleFS
 * 
 * @return timestamp: timestamp de modificación del fichero de configuración
 */
unsigned long obtenerTimestampFicheroConfiguracionLittleFS()
{
  // Valor por defecto para el timestamp (0 indica que no se encontró)
  unsigned long timestamp = 0;
  
   // Abrimos el fichero de configuración en modo lectura
   File ficheroLittleFS = LittleFS.open(RUTA_FICHERO_CONFIGURACION, "r");
  
   // Si el archivo tiene contenido ...
   if (ficheroLittleFS.available())
   {
     // ... leemos el timestamp de modificación del fichero de configuración
     timestamp = ficheroLittleFS.parseInt();
 
     // Cerramos el fichero de configuración en el sistema de archivos LittleFS
     ficheroLittleFS.close();
   }
   else
   {
     // ... mostramos un mensaje de advertencia
     registrarLog("WARNING", "No se encontró timestamp en el fichero de configuración en el sistema de archivos LittleFS");
   }
 
   // Devolvemos el timestamp
   return timestamp;
}
 
/**
 * Compara y copia un fichero del sistema de archivos LittleFS a la tarjeta SD
 * 
 * @param estampaTiempoLocalFicheroLittleFS: timestamp de modificación del fichero en el sistema de archivos LittleFS
 * @param estampaTiempoFicheroSD: timestamp de modificación del fichero en la tarjeta SD
 * @return void
 */
void compararTimeStampsYcopiarSiFicherosSDyLittleFSSonDiferentes(unsigned long estampaTiempoLocalFicheroLittleFS, unsigned long estampaTiempoFicheroSD)
{
  // Mostramos el timestamp de modificación del fichero en el sistema de archivos LittleFS
  registrarLog("INFO", "Última modificación del fichero de configuración local: " + obtenerFechaYHoraDesdeTimestamp(estampaTiempoLocalFicheroLittleFS));

  // Mostramos el timestamp de modificación del fichero en la tarjeta SD
  registrarLog("INFO", "Última modificación del fichero de configuración en la tarjeta SD: " + obtenerFechaYHoraDesdeTimestamp(estampaTiempoFicheroSD));

  // Si la tarjeta SD tiene un timestamp de modificación más reciente que 
  // el fichero de configuración en el sistema de archivos LittleFS, entonces ...
  if (estampaTiempoFicheroSD > estampaTiempoLocalFicheroLittleFS)
  {
    // ... copiamos el fichero de configuración de la tarjeta SD al sistema de archivos LittleFS
    copiarFicheroDeSDaLittleFS();

    // Mostramos un mensaje de resultado
    registrarLog("INFO", "Copiado el fichero de configuración de la tarjeta SD al sistema de archivos LittleFS guardado");
  }
  else
  {
    // Si el fichero de configuración en el sistema de archivos LittleFS tiene
    // un timestamp de modificación más reciente que el fichero de configuración en la tarjeta SD ó ...
    // ... si tiene ambos el mismo timestamp de modificación, entonces no hay que hacer nada
    registrarLog("INFO", "Los timestamps de modificación del fichero de configuración son iguales");
  }
}

/**
 * Copia un fichero de configuración de la tarjeta SD al sistema de archivos LittleFS
 * 
 * @return void
 */
void copiarFicheroDeSDaLittleFS()
{
  // Abrimos el fichero de configuración de la tarjeta SD para lectura
  File ficheroSD = SD.open(RUTA_FICHERO_CONFIGURACION, "r");

  // Abrimos el fichero de configuración en el sistema de archivos LittleFS para escritura
  File ficheroLittleFS = LittleFS.open(RUTA_FICHERO_CONFIGURACION, "w");

  // Copiamos el fichero de configuración de la tarjeta SD al sistema de archivos LittleFS
  while (ficheroSD.available())
  {
    // Copiamos el contenido del fichero de configuración de la tarjeta SD al sistema de archivos LittleFS
    ficheroLittleFS.write(ficheroSD.read());
  }

  // Obtenemos la estampa de tiempo del fichero en la tarjeta SD
  unsigned long estampaTiempoFicheroSD = ficheroSD.getLastWrite();

  // Sobrescribimos la estampa de tiempo en el fichero de configuración en el sistema de archivos LittleFS
  sobreescribirEstampaTiempoEnFichero(estampaTiempoFicheroSD);
  
  // Cerramos el fichero de configuración en el sistema de archivos LittleFS
  ficheroLittleFS.close();

  // Cerramos el fichero de configuración de la tarjeta SD
  ficheroSD.close();
}
 
/**
 * Escribe un timestamp en un fichero de configuración en el sistema de archivos LittleFS
 * 
 * @param timestamp: timestamp a escribir
 * @return void
 */
void sobreescribirEstampaTiempoEnFichero(unsigned long timestamp)
{
  // Abrimos el fichero de configuración en el sistema de archivos LittleFS en modo escritura, que sobrescribirá cualquier contenido existente
  File ficheroLittleFS = LittleFS.open(RUTA_FICHERO_CONFIGURACION, "w");

  // Escribimos el timestamp en el fichero de configuración en el sistema de archivos LittleFS
  ficheroLittleFS.println(timestamp);

  // Cerramos el fichero de configuración en el sistema de archivos LittleFS
  ficheroLittleFS.close();

  // Mostramos un mensaje de resultado
  registrarLog("INFO", "Estampa de tiempo escrita correctamente en fichero de configuración LittleFS");
}
 
/**
 * Convierte un timestamp UNIX a una cadena de fecha y hora formateada
 * 
 * @param timestamp: timestamp UNIX
 * @return fechaYHoraFormateada: cadena de fecha y hora formateada
 */
String obtenerFechaYHoraDesdeTimestamp(unsigned long timestamp)
{
  // Convertimos el timestamp UNIX a un tiempo_t
  time_t timeStamp = (time_t)timestamp;

  // Convertimos el tiempo_t a una estructura tm
  struct tm* timeinfo = localtime(&timeStamp);

  // Formateamos la fecha y hora
  char fechaYHoraFormateada[30];
  strftime(fechaYHoraFormateada, sizeof(fechaYHoraFormateada), "%Y-%m-%d %H:%M:%S", timeinfo);

  // Devolvemos la fecha y hora formateada
  return fechaYHoraFormateada;
}
 
/*******************************************************/
/********* Parseo de fichero de configuración **********/
/*******************************************************/
 
/**
 * Carga la configuración desde el archivo de configuración
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool parseaFicheroConfiguracionBase() 
{
  // Abrimos el fichero de configuración en modo lectura de LittleFS
  File ficheroConfiguracionLittleFS = LittleFS.open(RUTA_FICHERO_CONFIGURACION, "r");

  // Leemos el fichero de configuración línea por línea
  while (ficheroConfiguracionLittleFS.available())
  {
    // Leemos la línea del fichero de configuración
    String linea = ficheroConfiguracionLittleFS.readStringUntil('\n');
 
    // Eliminamos los espacios en blanco al principio y al final de la línea
    linea.trim();
 
    if (linea.startsWith(PROPIEDAD_WIFI_SSID))
    {
      wifiSSID = linea.substring(PROPIEDAD_WIFI_SSID_LENGTH + 1);
      wifiSSID.trim();
    }
    else if (linea.startsWith(PROPIEDAD_WIFI_PASSWORD))
    {
      wifiPassword = linea.substring(PROPIEDAD_WIFI_PASSWORD_LENGTH + 1);
      wifiPassword.trim();
    }
    else if (linea.startsWith(PROPIEDAD_URL_FIREBASE))
    {
      urlFirebase = linea.substring(PROPIEDAD_URL_FIREBASE_LENGTH + 1);
      urlFirebase.trim();
    }
    else if (linea.startsWith(PROPIEDAD_CLIENT_ID))
    {
      clientId = linea.substring(PROPIEDAD_CLIENT_ID_LENGTH + 1);
      clientId.trim();
    }
  }
 
  // Cerramos el fichero de configuración en el sistema de archivos LittleFS
  ficheroConfiguracionLittleFS.close();
 
  // Validamos si todos los campos del fichero de configuración en el sistema de archivos LittleFS están rellenos
  return parseaFicheroConfiguracionBaseValidarCamposRellenos();
}
 
/**
 * Valida si todos los campos del fichero de configuración en el sistema de archivos LittleFS están rellenos
 * 
 * @return bool: true si se encontró un error, false si no se encontró ningún error
 */
bool parseaFicheroConfiguracionBaseValidarCamposRellenos()
{
  // Inicializamos el valor de error encontrado
  bool errorEncontrado = false;

  // Creamos un String para almacenar el error encontrado
  String errorString = "Campos vacíos: ";

  // Si el SSID no está relleno ...
  if (wifiSSID.length() == 0)
  {
    // Almacenamos el error encontrado
    errorEncontrado = true;

    // Añadimos el error encontrado al String de errores
    errorString += "SSID ";
  }
  else
  {
    // Mostramos la SSID
    registrarLog("INFO", "SSID: " + wifiSSID);
  }

  // Si la URL de Firebase no está rellena ...
  if (urlFirebase.length() == 0)
  {
    // Almacenamos el error encontrado
    errorEncontrado = true;

    // Añadimos el error encontrado al String de errores
    errorString += "URL de Firebase ";
  }
  else
  {
    // Mostramos la URL de Firebase
    registrarLog("INFO", "URL de Firebase: " + urlFirebase);
  }

  // Si el ID del cliente no está relleno ...
  if (clientId.length() == 0)
  {
    // Almacenamos el error encontrado
    errorEncontrado = true;

    // Añadimos el error encontrado al String de errores
    errorString += "ID del cliente ";
  }
  else
  {
    // Mostramos el ID del cliente
    registrarLog("INFO", "ID del cliente: " + clientId);
  }
 
  // Si se encontró algún error ...
  if (errorEncontrado)
  {
    // Mostramos un mensaje de error
    registrarLog("FATAL", errorString);
  }
  else
  {
    // Mostramos un mensaje de información
    registrarLog("INFO", "Todos los campos del fichero de configuración (BASE) están rellenos");
  }

  // Devolvemos el valor de error encontrado
  return errorEncontrado;
}