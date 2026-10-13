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

#include <stddef.h>

/* Capacidade da fila, pilha, tabela hash e tamanho do código, incluindo o terminador '\0'. */
#define TAM_FILA 10
#define TAM_CODIGO_VOO 16
#define TAM_HASH 13
#define TAM_PILHA 20

/* ============================================================================
 * MÓDULO 1: TABELA HASH (Responsável: Jhonatan Mickael)
 * ============================================================================ */

/**
 * @struct voo
 * @brief Estrutura contendo as informações completas de uma aeronave.
 */
typedef struct voo {
    char codigoVoo[TAM_CODIGO_VOO];
    char companhia[30];
    char origem[20];
    char destino[20];
    int numPassageiros;
    float combustivelMin;
    char comando[20];
} Voo;

/**
 * @struct NoVoo
 * @brief Nó da lista encadeada para tratamento de colisões na Tabela Hash.
 */
typedef struct NoVoo {
    Voo dados;
    struct NoVoo *proximo;
} NoVoo;

/**
 * @struct TabelaHash
 * @brief Estrutura da Tabela Hash com encadeamento separado.
 */
typedef struct {
    NoVoo *tabela[TAM_HASH];
} TabelaHash;

/**
 * @brief Calcula o índice hash a partir do código do voo.
 * 
 * @param codigoVoo Ponteiro para a string constante contendo o código do voo.
 * @return int Índice calculado dentro do intervalo [0, TAM_HASH - 1].
 */
int funcaoHash(const char *codigoVoo);

/**
 * @brief Inicializa a tabela hash definindo todos os ponteiros dos baldes como NULL.
 * 
 * @param h Ponteiro para a TabelaHash a ser inicializada.
 */
void inicializarHash(TabelaHash *h);

/**
 * @brief Insere um voo na tabela hash. Trata colisões via encadeamento separado.
 * 
 * @param h Ponteiro para a TabelaHash onde o voo será inserido.
 * @param v Estrutura Voo contendo os dados da aeronave a ser salva.
 */
void inserirHash(TabelaHash *h, Voo v);

/**
 * @brief Busca um voo pelo seu código único na tabela hash.
 * 
 * @param h Ponteiro para a TabelaHash onde a busca será realizada.
 * @param codigoVoo Ponteiro para a string contendo o código do voo procurado.
 * @return Voo* Ponteiro para a estrutura Voo encontrada ou NULL se não existir.
 */
Voo* buscarHash(TabelaHash *h, const char *codigoVoo);

/**
 * @brief Libera toda a memória alocada dinamicamente para os nós da tabela hash.
 * 
 * @param h Ponteiro para a TabelaHash a ser desalocada.
 */
void liberarHash(TabelaHash *h);

/* ============================================================================
 * MÓDULO 2: FILA FIFO DE POUSO (Responsável: Maximus Eduardo)
 * ============================================================================ */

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

/* ============================================================================
 * MÓDULO 3: PILHA LIFO DA TORRE (Responsável: Roger)
 * ============================================================================ */

/**
 * @struct ComandoTorre
 * @brief Registro de um comando individual emitido pela torre de controle.
 */
typedef struct {
    char codigoVoo[TAM_CODIGO_VOO];
    char acao[30]; /* Ex: "AUTORIZAR_POUSO", "ALTERAR_ALTITUDE" */
} ComandoTorre;

/**
 * @struct PilhaTorre
 * @brief Pilha LIFO para histórico e operação de desfazer (Undo) de comandos.
 */
typedef struct {
    ComandoTorre itens[TAM_PILHA];
    int topo;
} PilhaTorre;

/**
 * @brief Inicializa a pilha de comandos definindo o topo como -1 (vazia).
 * 
 * @param pilha Ponteiro para a PilhaTorre a ser inicializada.
 */
void inicializarPilha(PilhaTorre *pilha);

/**
 * @brief Empilha um novo comando emitido pela torre de controle.
 * 
 * @param pilha Ponteiro para a PilhaTorre.
 * @param cmd Estrutura ComandoTorre a ser armazenada.
 * @return int Retorna 1 no sucesso ou 0 se a pilha estiver cheia ou ponteiro for NULL.
 */
int empilharComando(PilhaTorre *pilha, ComandoTorre cmd);

/**
 * @brief Desempilha o último comando registrado (operação de Undo).
 * 
 * @param pilha Ponteiro para a PilhaTorre.
 * @param cmd Ponteiro para onde o comando desempilhado será copiado.
 * @return int Retorna 1 no sucesso ou 0 se a pilha estiver vazia ou ponteiros forem NULL.
 */
int desempilharComando(PilhaTorre *pilha, ComandoTorre *cmd);

#endif /* AEROCONTROL_H */