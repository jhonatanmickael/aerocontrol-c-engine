/**
 * @file main.c
 * @brief Módulo 4: Função executável principal, testes de integração e demonstração do sistema.
 * @author Cauet Remigio
 * @date 2026
 */

#include "aerocontrol.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

/* Le uma linha inteira e rejeita entradas vazias ou maiores que o campo. */
static int lerTexto(const char *mensagem, char *destino, size_t capacidade) {
    int caractere;
    printf("%s", mensagem);
    fflush(stdout);
    if (fgets(destino, (int)capacidade, stdin) == NULL) {
        return 0;
    }
    size_t tamanho = strcspn(destino, "\n");
    if (destino[tamanho] != '\n') {
        caractere = getchar();
        if (caractere != '\n' && caractere != EOF) {
            while ((caractere = getchar()) != '\n' && caractere != EOF) {}
            printf("Entrada muito longa.\n");
            return 0;
        }
    }
    destino[tamanho] = '\0';
    if (tamanho == 0) {
        printf("Entrada vazia.\n");
        return 0;
    }
    return 1;
}

static int lerInteiro(const char *mensagem, int *valor) {
    char texto[64], *fim;
    if (!lerTexto(mensagem, texto, sizeof texto)) return 0;
    errno = 0;
    long numero = strtol(texto, &fim, 10);
    if (errno || fim == texto || *fim != '\0' || numero < 0 || numero > INT_MAX) {
        printf("Digite um numero inteiro nao negativo.\n");
        return 0;
    }
    *valor = (int)numero;
    return 1;
}

static void exibirVoo(const Voo *voo) {
    printf("Voo: %s | Companhia: %s\n", voo->codigoVoo, voo->companhia);
    printf("Origem: %s | Destino: %s\n", voo->origem, voo->destino);
    printf("Passageiros: %d | Combustivel: %.1f min | Comando: %s\n",
           voo->numPassageiros, voo->combustivelMin, voo->comando);
}

static void cadastrarVoo(TabelaHash *hash) {
    Voo voo = {0};
    char texto[64], *fim;
    if (!lerTexto("Codigo: ", voo.codigoVoo, sizeof voo.codigoVoo)) return;
    if (buscarHash(hash, voo.codigoVoo) != NULL) {
        printf("Esse voo ja esta cadastrado.\n");
        return;
    }
    if (!lerTexto("Companhia: ", voo.companhia, sizeof voo.companhia) ||
        !lerTexto("Origem: ", voo.origem, sizeof voo.origem) ||
        !lerTexto("Destino: ", voo.destino, sizeof voo.destino) ||
        !lerInteiro("Passageiros: ", &voo.numPassageiros) ||
        !lerTexto("Combustivel em minutos (use ponto decimal): ", texto, sizeof texto)) return;
    errno = 0;
    voo.combustivelMin = strtof(texto, &fim);
    if (errno || fim == texto || *fim != '\0' || !isfinite(voo.combustivelMin) || voo.combustivelMin < 0) {
        printf("Quantidade de combustivel invalida.\n");
        return;
    }
    strcpy(voo.comando, "AGUARDANDO");
    inserirHash(hash, voo);
    if (buscarHash(hash, voo.codigoVoo) != NULL)
        printf("Voo %s cadastrado no indice %d.\n", voo.codigoVoo, funcaoHash(voo.codigoVoo));
}

void exibirMenu(void) {
    printf("\n====================================================\n");
    printf("        AEROCONTROL C-ENGINE - TORRE DE CONTROLE   \n");
    printf("====================================================\n");
    printf("1. Consultar Voo (Tabela Hash)\n");
    printf("2. Cadastrar Novo Voo (Tabela Hash)\n");
    printf("3. Enfileirar Voo para Pouso (Fila FIFO)\n");
    printf("4. Autorizar Pouso / Desenfileirar Voo\n");
    printf("5. Registrar Comando da Torre (Pilha LIFO)\n");
    printf("6. Desfazer Ultimo Comando da Torre (UNDO)\n");
    printf("0. Sair\n");
    printf("----------------------------------------------------\n");
    printf("Escolha uma opcao: ");
}

int main(void)
{
    FilaPouso fila;
    TabelaHash hash;
    PilhaTorre pilha;
    int opcao = -1;
    char codigo[TAM_CODIGO_VOO];
    ComandoTorre comando;

    inicializarHash(&hash);
    inicializarPilha(&pilha);
    inicializarFila(&fila);

    /* Dados iniciais para experimentar as opcoes do menu. */
    Voo voos[] = {
        {"LA3042", "LATAM", "Sao Paulo", "Maceio", 150, 90.0f, "AGUARDANDO"},
        {"AD2020", "Azul", "Recife", "Maceio", 120, 60.0f, "AGUARDANDO"},
        {"G31234", "GOL", "Brasilia", "Maceio", 140, 80.0f, "AGUARDANDO"},
        {"TP0088", "TAP", "Lisboa", "Maceio", 200, 110.0f, "AGUARDANDO"}
    };
    for (size_t i = 0; i < sizeof voos / sizeof voos[0]; i++) {
        inserirHash(&hash, voos[i]);
    }
    printf("Colisao de teste: LA3042 e AD2020 no indice %d.\n", funcaoHash("LA3042"));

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

    /* Repete o menu; cada case trata uma das escolhas. */
    do {
        exibirMenu();
        if (!lerInteiro("", &opcao)) {
            if (feof(stdin) || ferror(stdin)) break;
            continue;
        }
        switch (opcao) {
            case 1: {
                if (!lerTexto("Codigo do voo: ", codigo, sizeof codigo)) break;
                Voo *voo = buscarHash(&hash, codigo);
                if (voo != NULL) exibirVoo(voo);
                else printf("Voo nao encontrado.\n");
                break;
            }
            case 2:
                cadastrarVoo(&hash);
                break;
            case 3: {
                if (!lerTexto("Codigo do voo: ", codigo, sizeof codigo)) break;
                if (buscarHash(&hash, codigo) == NULL) {
                    printf("Cadastre o voo antes de enfileirar.\n");
                    break;
                }
                int repetido = 0;
                for (int i = 0; i < fila.quantidade; i++) {
                    int indice = (fila.inicio + i) % TAM_FILA;
                    if (strcmp(fila.voos[indice], codigo) == 0) repetido = 1;
                }
                if (repetido) printf("O voo ja esta na fila.\n");
                else if (enfileirarPouso(&fila, codigo))
                    printf("Voo %s enfileirado. Aguardando: %d.\n", codigo, fila.quantidade);
                else printf("Fila cheia.\n");
                break;
            }
            case 4:
                if (fila.quantidade == 0) {
                    printf("Nao ha voos aguardando pouso.\n");
                    break;
                }
                if (pilha.topo >= TAM_PILHA - 1) {
                    printf("Historico cheio. Remova um registro antes de autorizar.\n");
                    break;
                }
                if (desenfileirarPouso(&fila, codigo)) {
                    strcpy(comando.codigoVoo, codigo);
                    strcpy(comando.acao, "AUTORIZAR_POUSO");
                    empilharComando(&pilha, comando);
                    printf("Pouso autorizado: %s. Comando registrado. Aguardando: %d.\n",
                           codigo, fila.quantidade);
                }
                break;
            case 5:
                if (!lerTexto("Codigo do voo: ", comando.codigoVoo, sizeof comando.codigoVoo)) break;
                if (buscarHash(&hash, comando.codigoVoo) == NULL) {
                    printf("Voo nao encontrado.\n");
                    break;
                }
                if (!lerTexto("Acao da torre: ", comando.acao, sizeof comando.acao)) break;
                if (empilharComando(&pilha, comando)) printf("Comando registrado.\n");
                else printf("Pilha de comandos cheia.\n");
                break;
            case 6:
                if (desempilharComando(&pilha, &comando)) {
                    printf("UNDO: registro removido: %s / %s.\n", comando.codigoVoo, comando.acao);
                    printf("O pop remove o registro; nao reverte um pouso nem altera a fila.\n");
                } else printf("Nao ha comandos para desfazer.\n");
                break;
            case 0:
                printf("Encerrando AeroControl.\n");
                break;
            default:
                printf("Opcao invalida. Escolha de 0 a 6.\n");
        }
    } while (!feof(stdin) && !ferror(stdin) && opcao != 0);

    liberarHash(&hash);
    return 0;
}
