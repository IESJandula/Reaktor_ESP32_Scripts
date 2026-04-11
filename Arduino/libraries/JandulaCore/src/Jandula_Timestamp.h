#pragma once

// Biblioteca de Arduino
#include <Arduino.h>

// time.h: sirve para manejar fechas y horas
#include <time.h>

/**
 * Obtiene la fecha y hora formateada desde un timestamp
 * 
 * @param timestamp: timestamp
 * @return fechaYHoraFormateada: fecha y hora formateada
 */
String obtenerFechaYHoraDesdeTimestamp(unsigned long timestamp);

/**
 * Obtiene la marca temporal del log
 * 
 * @return String: marca temporal del log
 */
String obtenerMarcaTemporalLog();