/**
 * @file fila.c
 * @brief Módulo 2: Implementação da Fila FIFO de Aproximação e Pouso.
 * @author Maximus Eduardo
 * @date 2026
 */

#include "aerocontrol.h"

#include <string.h>

void inicializarFila(FilaPouso *fila) {
    if (fila == NULL) {
        return;
    }

    fila->inicio = 0;
    fila->fim = 0;
    fila->quantidade = 0;
}

int enfileirarPouso(FilaPouso *fila, const char *codigoVoo) {
    size_t tamanho;

    if (fila == NULL || codigoVoo == NULL || fila->quantidade == TAM_FILA) {
        return 0;
    }

    tamanho = strlen(codigoVoo);
    if (tamanho == 0 || tamanho >= TAM_CODIGO_VOO) {
        return 0;
    }

    memcpy(fila->voos[fila->fim], codigoVoo, tamanho + 1);
    fila->fim = (fila->fim + 1) % TAM_FILA;
    fila->quantidade++;
    return 1;
}

int desenfileirarPouso(FilaPouso *fila, char codigoVoo[TAM_CODIGO_VOO]) {
    if (fila == NULL || codigoVoo == NULL || fila->quantidade == 0) {
        return 0;
    }

    strcpy(codigoVoo, fila->voos[fila->inicio]);
    fila->inicio = (fila->inicio + 1) % TAM_FILA;
    fila->quantidade--;
    return 1;
}
