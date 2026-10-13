/**
 * @file hash.c
 * @brief Módulo 1: Implementação da Tabela Hash com Encadeamento Separado.
 * @author Jhonatan Mickael
 * @date 2026
 */

#include "aerocontrol.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Calcula o índice da Tabela Hash utilizando a soma dos caracteres ASCII do código do voo.
 * 
 * @param codigoVoo Ponteiro para a string constante contendo o código do voo.
 * @return int Índice calculado dentro do intervalo [0, TAM_HASH - 1]. Retorna 0 se o ponteiro for NULL.
 */
int funcaoHash(const char *codigoVoo) {
    if (codigoVoo == NULL) {
        return 0;
    }

    int soma = 0;
    for (int i = 0; codigoVoo[i] != '\0'; i++) {
        soma += (unsigned char)codigoVoo[i];
    }

    return soma % TAM_HASH;
}

/**
 * @brief Inicializa a Tabela Hash definindo todos as posições/baldes como NULL.
 * 
 * @param h Ponteiro para a estrutura TabelaHash a ser inicializada.
 */
void inicializarHash(TabelaHash *h) {
    if (h == NULL) {
        return;
    }

    for (int i = 0; i < TAM_HASH; i++) {
        h->tabela[i] = NULL;
    }
}

/**
 * @brief Insere um voo na Tabela Hash. Trata colisões através de encadeamento separado (no início da lista encadeada).
 * 
 * @param h Ponteiro para a TabelaHash onde o voo será inserido.
 * @param v Estrutura Voo contendo os dados da aeronave a ser cadastrada.
 */
void inserirHash(TabelaHash *h, Voo v) {
    if (h == NULL) {
        return;
    }

    int indice = funcaoHash(v.codigoVoo);
    NoVoo *novoNo = (NoVoo *)malloc(sizeof(NoVoo));

    if (novoNo == NULL) {
        printf("[ERRO] Falha ao alocar memória para o voo %s!\n", v.codigoVoo);
        return;
    }

    novoNo->dados = v;
    novoNo->proximo = h->tabela[indice];
    h->tabela[indice] = novoNo;
}

/**
 * @brief Realiza a busca de um voo pelo seu código único na Tabela Hash.
 * 
 * @param h Ponteiro para a TabelaHash onde a busca será realizada.
 * @param codigoVoo Ponteiro para a string contendo o código do voo procurado.
 * @return Voo* Ponteiro para a estrutura Voo encontrada ou NULL caso não exista ou parâmetros inválidos.
 */
Voo* buscarHash(TabelaHash *h, const char *codigoVoo) {
    if (h == NULL || codigoVoo == NULL) {
        return NULL;
    }

    int indice = funcaoHash(codigoVoo);
    NoVoo *atual = h->tabela[indice];

    while (atual != NULL) {
        if (strcmp(atual->dados.codigoVoo, codigoVoo) == 0) {
            return &(atual->dados);
        }
        atual = atual->proximo;
    }

    return NULL;
}

/**
 * @brief Percorre toda a Tabela Hash e libera a memória alocada dinamicamente para cada nó das listas encadeadas.
 * 
 * @param h Ponteiro para a TabelaHash a ser desalocada.
 */
void liberarHash(TabelaHash *h) {
    if (h == NULL) {
        return;
    }

    for (int i = 0; i < TAM_HASH; i++) {
        NoVoo *atual = h->tabela[i];
        while (atual != NULL) {
            NoVoo *temp = atual;
            atual = atual->proximo;
            free(temp);
        }
        h->tabela[i] = NULL;
    }
}