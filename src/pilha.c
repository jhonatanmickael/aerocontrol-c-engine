/**
 * @file pilha.c
 * @brief Módulo 3: Implementação da Pilha LIFO de Comandos da Torre de Controle.
 * @author Roger
 * @date 2026
 */

#include "aerocontrol.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Inicializa a pilha de comandos definindo o topo como -1 (vazia).
 * 
 * @param pilha Ponteiro para a PilhaTorre a ser inicializada.
 */
void inicializarPilha(PilhaTorre *pilha) {
    if (pilha == NULL) {
        return;
    }
    pilha->topo = -1;
}

/**
 * @brief Empilha um novo comando emitido pela torre de controle.
 * 
 * @param pilha Ponteiro para a PilhaTorre onde o comando será inserido.
 * @param cmd Estrutura ComandoTorre a ser armazenada no topo.
 * @return int Retorna 1 no sucesso ou 0 se a pilha estiver cheia ou o ponteiro for NULL.
 */
int empilharComando(PilhaTorre *pilha, ComandoTorre cmd) {
    if (pilha == NULL || pilha->topo >= TAM_PILHA - 1) {
        return 0;
    }

    pilha->topo++;
    pilha->itens[pilha->topo] = cmd;
    return 1;
}

/**
 * @brief Desempilha o último comando registrado (operação de Undo).
 * 
 * @param pilha Ponteiro para a PilhaTorre de onde o comando será removido.
 * @param cmd Ponteiro para a estrutura onde os dados do comando removido serão copiados.
 * @return int Retorna 1 no sucesso ou 0 se a pilha estiver vazia ou algum ponteiro for NULL.
 */
int desempilharComando(PilhaTorre *pilha, ComandoTorre *cmd) {
    if (pilha == NULL || cmd == NULL || pilha->topo < 0) {
        return 0;
    }

    *cmd = pilha->itens[pilha->topo];
    pilha->topo--;
    return 1;
}