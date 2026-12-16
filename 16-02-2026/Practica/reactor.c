#include "reactor.h"
#include <stdio.h>
#include <stdlib.h>
    
int crear_reactor(Reactor *const reac, const int id_sensor, const int capacidad_maxima){
  if (reac == NULL) {
        return ERR_NULL_POINTER;
    }
    if (capacidad_maxima <= 0) {
        return ERR_INVALID_RANGE;
    }

    reac->registro_temperaturas = (int *)calloc((size_t)capacidad_maxima, sizeof(int));
    if (reac->registro_temperaturas == NULL) {
        reac->cantidad_lecturas = 0;
        reac->capacidad_maxima = 0;
        return ERR_NO_MEMORY;
    }

    reac->id_sensor = id_sensor;
    reac->cantidad_lecturas = 0;
    reac->capacidad_maxima = capacidad_maxima;

    return SUCCESS;
}

int registrar_lectura_directa(Reactor *const reac, const int temperatura, int *const lectura_guardada){
     if (reac == NULL || lectura_guardada == NULL) {
        return ERR_NULL_POINTER;
    }
    if (reac->registro_temperaturas == NULL) {
        return ERR_NULL_POINTER;
    }
    if (temperatura < TEMP_CERO_ABSOLUTO) {
        return ERR_SENSOR_FAULT;
    }
    if (reac->cantidad_lecturas >= reac->capacidad_maxima) {
        return ERR_INVALID_RANGE;
    }

    reac->registro_temperaturas[reac->cantidad_lecturas] = temperatura;
    reac->cantidad_lecturas++;
    *lectura_guardada = temperatura;

    return SUCCESS;
}
int registrar_lectura_calibrada(Reactor *const reac, const int temperatura_cruda, const int offset_calibracion, int *const lectura_calibrada){
    if (reac == NULL || lectura_calibrada == NULL) {
        return ERR_NULL_POINTER;
    }
    if (reac->registro_temperaturas == NULL) {
        return ERR_NULL_POINTER;
    }
    if (reac->cantidad_lecturas >= reac->capacidad_maxima) {
        return ERR_INVALID_RANGE;
    }

    const int temperatura_final = temperatura_cruda + offset_calibracion;
    if (temperatura_final < TEMP_CERO_ABSOLUTO) {
        return ERR_SENSOR_FAULT;
    }

    reac->registro_temperaturas[reac->cantidad_lecturas] = temperatura_final;
    reac->cantidad_lecturas++;
    *lectura_calibrada = temperatura_final;

    return SUCCESS;
}
int evaluar_estabilidad_termica(const int temp_celsius) {
    if (temp_celsius < TEMP_CERO_ABSOLUTO) {
        return -1;
    }
    if (temp_celsius >= TEMP_MINIMA_SEGURA && temp_celsius <= TEMP_MAXIMA_SEGURA) {
        return 1;
    }
    return 0;
}

int destruir_reactor(Reactor *const reac) {
    if (reac == NULL) {
        return ERR_NULL_POINTER;
    }

    free(reac->registro_temperaturas);
    reac->registro_temperaturas = NULL;
    reac->cantidad_lecturas = 0;
    reac->capacidad_maxima = 0;
    reac->id_sensor = 0;

    return SUCCESS;
}