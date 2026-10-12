/**
 * @file aerocontrol.h
 * @brief Cabeçalho centralizador e contrato compartilhado do AeroControl C-Engine.
 *        Define as estruturas de dados globais (Voo, TabelaHash, FilaPouso, PilhaTorre) 
 *        e integra os protótipos de todos os módulos funcionais da aplicação.
 * @author Jhonatan Mickael, Maximus Eduardo, Cauet Remigio, Roger
 * @date 2026
 */

#ifndef AEROCONTROL_H
#define AEROCONTROL_H

/* Capacidade da fila e tamanho do código, incluindo o terminador '\0'. */
#define TAM_FILA 10
#define TAM_CODIGO_VOO 16

typedef struct {
    char voos[TAM_FILA][TAM_CODIGO_VOO];
    int inicio;     /* Índice do próximo voo a sair. */
    int fim;        /* Índice da próxima posição a receber um voo. */
    int quantidade;
} FilaPouso;

/** Inicializa (ou esvazia) a fila. */
void inicializarFila(FilaPouso *fila);

/**
 * Copia o código para o fim da fila.
 * Retorna 1 no sucesso ou 0 se a fila estiver cheia ou os argumentos
 * forem inválidos (código vazio ou com TAM_CODIGO_VOO caracteres ou mais).
 */
int enfileirarPouso(FilaPouso *fila, const char *codigoVoo);

/**
 * Retira o primeiro código e o copia para codigoVoo, que deve ter espaço
 * para TAM_CODIGO_VOO caracteres. Retorna 1 no sucesso ou 0 se a fila
 * estiver vazia ou algum argumento for NULL. Na falha, preserva a saída.
 */
int desenfileirarPouso(FilaPouso *fila, char codigoVoo[TAM_CODIGO_VOO]);

#endif /* AEROCONTROL_H */
