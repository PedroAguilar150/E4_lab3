/**
 * @file alumno.c
 * @author Pedro Aguilar
 */
#include "alumno.h"
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
//////////////// MODIFIQUE ESTO
/** \brief cantidad máxima de instancias estaticas de la clase gpio */
#ifndef GPIO_MAX_INSTANCES // si no se define GPIO_MAX_INSTANCES, se define con un valor por defecto de 10
#define GPIO_MAX_INSTANCES 15
#endif
/** @brief Función para asignar memoria a un nuevo alumno 
 * @return Un puntero al nuevo alumno creado, o NULL en caso de error.
*/
static alumno_t alumno_allocate(void);
/** @brief Estructura privada del alumno */
struct alumno_s {
    char nombre[30];
    char apellido[30];
    int documento;
    /////////////// MODIFIQUE ESTO
    #ifdef GPIO_MAX_INSTANCES
    bool ocupada; // para saber si la instancia está ocupada o no
    #endif
    /////////////// MODIFIQUE ESTO
};

/** @brief Función que serializa un campo de texto en formato JSON.
 * @param etiqueta La etiqueta del campo.
 * @param dato El dato del campo.
 * @param cadena Es donde se guardará la cadena serializada.
 * @param tamanio El tamaño de la cadena.
 * @return El número de caracteres escritos, o -1 en caso de error.
 */
static int serializar_texto(const char * etiqueta, const char * dato, char * cadena, int tamanio) {
    return snprintf(cadena, tamanio, "\"%s\":\"%s\"", etiqueta, dato);
}

/**
 * @brief Función que serializa un campo numérico en formato JSON.
 * @param etiqueta La etiqueta del campo.
 * @param dato El dato del campo.
 * @param cadena Es la cadena donde se guardará la cadena serializada.
 * @param tamanio El tamaño de la cadena.
 * @return El número de caracteres escritos, o -1 en caso de error.
 */
static int serializar_numerico(const char * etiqueta, int dato, char * cadena, int tamanio) {
    return snprintf(cadena, tamanio, "\"%s\":%d", etiqueta, dato);
}

/** @brief Función para crear un nuevo alumno.
 * @param nombre El nombre del alumno.
 * @param apellido El apellido del alumno.
 * @param documento El documento del alumno.
 * @return Un puntero al nuevo alumno creado, o NULL en caso de error.
 */

alumno_t alumno_crear(const char * nombre, const char * apellido, int documento) {
    #ifdef GPIO_MAX_INSTANCES
    alumno_t self = alumno_allocate(); 
    #else
    alumno_t self = malloc(sizeof(struct alumno_s));
    #endif
    if (self) {
        snprintf(self->nombre, sizeof(self->nombre), "%s", nombre);
        snprintf(self->apellido, sizeof(self->apellido), "%s", apellido);
        self->documento = documento;
    }

    return self;
}

///////////

#ifdef GPIO_MAX_INSTANCES
// otra forma(esto hiria despues de create)
alumno_t alumno_allocate(void){
    static struct alumno_s instances [GPIO_MAX_INSTANCES]= {0}; // asigno memoria para la estructura, la ventaja es que no tengo que preocuparme por liberar la memoria, la desventaja es que solo puedo crear una instancia de esta estructura    
    alumno_t result = NULL;
    for(int indice = 0; indice < GPIO_MAX_INSTANCES; indice++){ 
        if(!instances[indice].ocupada){ // busco una instancia libre
            instances[indice].ocupada = true; // marco la instancia como ocupada
            result = &instances[indice]; // asigno la dirección de la instancia a result
            break;
    }
}
return result;
}
#endif
//////////

//creo una funcion para no repetir codigo y evitar el desborde del buffer, esta funcion se encarga de verificar si
// la cantidad de caracteres escritos es valida y no excede el espacio disponible en el buffer
// esto es para evitar la corrupcion de memoria
int verificacion(int escrito, int espacio_libre, int acumulado) {
    if (escrito < 0 || escrito > (espacio_libre - acumulado)) {
        return -1;
    }
    return escrito;
}

/** 
 * @brief Función principal de serialización.
 * @param alumno El puntero a la estructura del alumno.
 * @param cadena La cadena donde se guardará la cadena serializada.
 * @param tamanio_total El tamaño total de la cadena.
 * @return El número de caracteres escritos, o -1 en caso de error.
 */
int alumno_serializar(const struct alumno_s * alumno, char * cadena, int tamanio_total) {

    // verifico que los punteros no esten en nulo
    if (alumno == NULL || cadena == NULL) {
        // si son nulos retorno -1 para indicar un error
        return -1;
    }

    // JSON es una forma de guardar y enviar datos en formato texto, de manera ordenada.
    //  es veria asi: {"Nombre":"x","Apellido":"x","Documento":123}
    int espacio_libre = tamanio_total; // el espacio libre es el tamaño total de la cadena al inicio
    int escrito = 0;   // escrito es la cantidad de caracteres escritos en cada llamada a snprintf o a las funciones de
                       // serialización
    int acumulado = 0; // acumulado es la cantidad total de caracteres escritos hasta el momento, se va actualizando con
                       // cada llamada a snprintf o a las funciones de serialización

    // comienzo a escribir en formato JSON/
    escrito = snprintf(cadena + acumulado, espacio_libre, "{");
    // aqui agrego la correcion para evitar el desborde usando la funcion de verificacion
    escrito = verificacion(escrito, espacio_libre, acumulado);
    if (escrito == -1) {
        return -1; // si hay un error por espacio insuficiente retorno -1
    }
    acumulado = acumulado + escrito;

    // uso serializar_texto para escribir el nombre
    escrito = serializar_texto("Nombre", alumno->nombre, cadena + acumulado, espacio_libre - acumulado);
    escrito = verificacion(escrito, espacio_libre, acumulado);
    if (escrito == -1) {
        return -1;
    }
    acumulado = acumulado + escrito;

    // agrego una coma para separar los campos
    escrito = snprintf(cadena + acumulado, espacio_libre - acumulado, ",");
    escrito = verificacion(escrito, espacio_libre, acumulado);
    if (escrito == -1) {
        return -1;
    }
    acumulado = acumulado + escrito;

    // uso serializar_texto para escribir el apellido
    escrito = serializar_texto("Apellido", alumno->apellido, cadena + acumulado, espacio_libre - acumulado);
    escrito = verificacion(escrito, espacio_libre, acumulado);
    if (escrito == -1) {
        return -1;
    }
    acumulado = acumulado + escrito;

    // agrego otra coma para separar los campos
    escrito = snprintf(cadena + acumulado, espacio_libre - acumulado, ",");
    escrito = verificacion(escrito, espacio_libre, acumulado);
    if (escrito == -1) {
        return -1;
    }
    acumulado = acumulado + escrito;

    // uso serializar_numerico para escribir el documento
    escrito = serializar_numerico("Documento", alumno->documento, cadena + acumulado, espacio_libre - acumulado);
    escrito = verificacion(escrito, espacio_libre, acumulado);
    if (escrito == -1) {
        return -1;
    }
    acumulado = acumulado + escrito;

    // cierro el formato JSON
    escrito = snprintf(cadena + acumulado, espacio_libre - acumulado, "}");
    escrito = verificacion(escrito, espacio_libre, acumulado);
    if (escrito == -1) {
        return -1;
    }
    acumulado = acumulado + escrito;

    // verifico que no haya un error por espacio insuficiente
    if (acumulado >= tamanio_total) {
        return -1;
    }
    // retorno el total de caracteres escritos
    return acumulado;
}
