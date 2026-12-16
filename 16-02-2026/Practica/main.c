#include <stdio.h>
#include "reactor.h"

static void mostrar_mensaje_error(const int codigo_error) {
    switch (codigo_error) {
        case ERR_NULL_POINTER:
            printf("Error puntero nulo o reactor no inicializado.\n");
            break;
        case ERR_INVALID_RANGE:
            printf("Error buffer lleno o parametro fuera de rango valido.\n");
            break;
        case ERR_NO_MEMORY:
            printf("Error memoria insuficiente en el Heap.\n");
            break;
        case ERR_SENSOR_FAULT:
            printf("Error falla fisica de sensor (lectura menor a %d C).\n", TEMP_CERO_ABSOLUTO);
            break;
        default:
            printf("error desconocido (codigo %d).\n", codigo_error);
            break;
    }
}
static void limpiar_buffer_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    Reactor r1;
    int opcion = -1;
    int temp = 0;
    int offset = 0;
    int lectura_resultado = 0;

    int estado = crear_reactor(&r1, 302, 4);
    if (estado != SUCCESS) {
        mostrar_mensaje_error(estado);
        return 1;
    }

    printf("Sensor %d iniciado correctamente (capacidad maxima: %d).\n", r1.id_sensor, r1.capacidad_maxima);

    do {
        printf("\n=== REACTOR #%d (Lecturas: %d/%d) ===\n",
               r1.id_sensor, r1.cantidad_lecturas, r1.capacidad_maxima);
        printf("1.Registrar lectura directa\n");
        printf("2.Registrar lectura calibrada\n");
        printf("3.Evaluar estabilidad termica\n");
        printf("0.Salir\n");
        printf("Opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("entrada invalida ingrese un numero\n");
            limpiar_buffer_stdin();
            opcion = -1;
            continue;
        }

        if (opcion == 1) {
            printf("Ingrese temperatura (C): ");
            if (scanf("%d", &temp) != 1) {
                printf("entrada invalida\n");
                limpiar_buffer_stdin();
                continue;
            }

            estado = registrar_lectura_directa(&r1, temp, &lectura_resultado);
            if (estado == SUCCESS) {
                printf("Lectura directa: %d C\n", lectura_resultado);
            } else {
                mostrar_mensaje_error(estado);
            }

        } else if (opcion == 2) {
            printf("Ingrese temperatura (C): ");
            if (scanf("%d", &temp) != 1) {
                printf("Entrada invalida.\n");
                limpiar_buffer_stdin();
                continue;
            }

            printf("Ingrese offset calibracion: ");
            if (scanf("%d", &offset) != 1) {
                printf("Entrada invalida.\n");
                limpiar_buffer_stdin();
                continue;
            }

            estado = registrar_lectura_calibrada(&r1, temp, offset, &lectura_resultado);
            if (estado == SUCCESS) {
                printf("Lectura calibrada: %d C\n", lectura_resultado);
            } else {
                mostrar_mensaje_error(estado);
            }

        } else if (opcion == 3) {
            printf("Ingrese temperatura a evaluar (C): ");
            if (scanf("%d", &temp) != 1) {
                printf("entrada invalida\n");
                limpiar_buffer_stdin();
                continue;
            }

            const int est = evaluar_estabilidad_termica(temp);
            if (est == -1) {
                printf("Estabilidad termica: -1 (falla de sensor porque esta debajo del cero absoluto)\n");
            } else if (est == 1) {
                printf("Estabilidad termica: 1 (rango optimo: %d C a %d C)\n",
                       TEMP_MINIMA_SEGURA, TEMP_MAXIMA_SEGURA);
            } else {
                printf("Estabilidad termica: 0 (alerta termica:fuera de rango seguro)\n");
            }

        } else if (opcion != 0) {
            printf("op invalida\n");
        }

    } while (opcion != 0);

    estado = destruir_reactor(&r1);
    if (estado != SUCCESS) {
        mostrar_mensaje_error(estado);
        return 1;
    }

    printf("Recursos del reactor liberados correctamente\n");
    return 0;
}