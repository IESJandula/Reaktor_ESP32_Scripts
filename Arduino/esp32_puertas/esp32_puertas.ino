#include "Jandula_Actuador_Puerta.h"

// error encontrado: sirve para almacenar el error encontrado
bool errorEncontrado = false;

// tiempo del último reintento de setup en milisegundos
static unsigned long ultimoReintentoSetup = 0;

// tiempo del último check de acciones en milisegundos
static unsigned long ultimoCheckAcciones = 0;

/**
 * Función para inicializar el ESP32
 */
void setup()
{
  // Inicializamos la comunicación serial
  Serial.begin(115200);

  // Esperamos a que se estabilice la comunicación serial
  delay(200);

  // Test de los relés
  testReles();

  // Inicializamos el sistema de logging
  inicializarLogging();

  // Setup del sistema
  errorEncontrado = setupSistema();
}

/**
 * Función para testear los relés
 */
void testReles()
{
  // Pines de los relés
  const int reles[] = {12, 13};

  // Inicializamos los pines de los relés como salidas y los apagamos
  for (int i = 0; i < 2; i++)
  {
    pinMode(reles[i], OUTPUT);
    digitalWrite(reles[i], LOW);
  }
}

/**
 * Función para ejecutar el bucle principal
 */
void loop()
{
  // Gestionamos el logging
  loopLogging();

  // Si hay ningún error general se hace un delay de 60 segundos
  if (errorEncontrado && (millis() - ultimoReintentoSetup >= 60000))
  {
    // Gestionamos el mensaje de error
    registrarLog(F("ERROR: Siguiente reintento en 60 segundos"));

    // ... actualizamos el tiempo del último reintento de setup
    ultimoReintentoSetup = millis();

    // ... reintentamos el setup
    errorEncontrado = setupSistema();
  }
  else if (!errorEncontrado && millis() - ultimoCheckAcciones >= 10000)
  {
    // Actualizamos el tiempo del último check de acciones
    ultimoCheckAcciones = millis();
    
    // Ejecutamos el bucle principal del sistema
    loopSistema();
  }
}