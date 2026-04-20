/**
 * @file alumno.h
 * @author Pedro Aguilar
 * @brief Definición de la estructura del alumno, crear y serializar.
 */
#ifndef ALUMNO_H_
#define ALUMNO_H_

#include <stdio.h>
#include <stdbool.h>
#include <config.h>

/** @brief puntero a la estructura del alumno */
typedef struct alumno_s * alumno_t;

/** @brief Crea una instancia de la estructura del alumno.
 * @param nombre El nombre del alumno.
 * @param apellido El apellido del alumno.
 * @param documento El número de documento del alumno.
 * @return El puntero a la estructura del alumno creada, o NULL en caso de error.
 */
alumno_t alumno_crear(const char * nombre, const char * apellido, int documento);

/** @brief funcion de serialización de la estructura del alumno a formato JSON.
 * @param alumno El puntero a la estructura del alumno.
 * @param cadena Donde se guardará la cadena serializada.
 * @param tamanio_total El tamaño total del buffer.
    * @return El número de caracteres escritos, o -1 en caso de error.
 */
int alumno_serializar(const struct alumno_s * alumno, char * cadena, int tamanio_total);

#endif
