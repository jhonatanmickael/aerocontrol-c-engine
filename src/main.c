/**
 * @file main.c
 * @brief Módulo 4: Função executável principal, testes de integração e demonstração do sistema.
 * @author Cauet Remigio
 * @date 2026
 */

#include "aerocontrol.h"
#include <stdio.h>

int main(void)
{
    FilaPouso fila;
    inicializarFila(&fila);

    if (enfileirarPouso(&fila, "LA3042")) {
        printf("Voo LA3042 entrou na fila.\n");
    } else {
        printf("Nao foi possivel enfileirar LA3042.\n");
    }

    if (enfileirarPouso(&fila, "AD2020")) {
        printf("Voo AD2020 entrou na fila.\n");
    } else {
        printf("Nao foi possivel enfileirar AD2020.\n");
    }

    if (enfileirarPouso(&fila, "G31234")) {
        printf("Voo G31234 entrou na fila.\n");
    } else {
        printf("Nao foi possivel enfileirar G31234.\n");
    }

    printf("Voos na fila: %d\n", fila.quantidade);

    return 0;
}