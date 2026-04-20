    /**
     * @file main.c
     * @author Pedro Aguilar
     */
    #include "alumno.h"
    #include <stdio.h>

    /** @brief Punto de entrada principal  */
    int main(void) {
        char cadena[200];
        alumno_t alumno_prueba = alumno_crear("Aguilar", "Pedro", 50518728);
        int resultado = alumno_serializar(alumno_prueba, cadena, sizeof(cadena));
        if (resultado == -1) {
            // si hay error entonces muestro este mensaje
            printf("Error: espacio insuficiente\n");
            return 1;
        }else{
            // si no hay error entonces muestro la cadena serializada
            printf("Alumno serializado: %s\n", cadena);
        }
        return 0;
    }