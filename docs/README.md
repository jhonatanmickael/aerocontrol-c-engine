# AeroControl C-Engine

Sistema de controle operacional de voos, aproximação e histórico para a torre de controle de um aeroporto internacional. Desenvolvido em linguagem C para a avaliação prática AB1 da disciplina Programação 2 da Universidade Federal de Alagoas (UFAL) - Campus Arapiraca / Pólo Penedo.

---

## Integrantes da Equipe
- **Pessoa 1:** Jhonatan Mickael (Tabela Hash / Módulo 1)
- **Pessoa 2:** Maximus Eduardo (Fila FIFO / Módulo 2)
- **Pessoa 3:** Roger (Pilha LIFO / Módulo 3)
- **Pessoa 4:** Cauet Remigio (Integração, Testes na main() e Apresentação)

---

## Sobre o Projeto
O AeroControl C-Engine foi desenvolvido focado em alto desempenho e controle rigoroso de memória, utilizando três estruturas de dados fundamentais:

1. **Tabela Hash com Encadeamento Separado (TabelaHash):** Busca instantânea O(1) médio de voos pelo código único (ex: "LA3042"). Tratamento de colisões via Lista Encadeada Simples (NoVoo).
2. **Fila FIFO (FilaPouso):** Gerenciamento cronológico das aeronaves na aproximação final aguardando autorização para pouso (Primeiro a Entrar, Primeiro a Sair).
3. **Pilha LIFO (PilhaTorre):** Registro de comandos da torre de controle com suporte a operações de Undo (desfazer a última ação).

---

## Estrutura do Código

```text
aerocontrol-c-engine/
├── docs/
│   ├── LICENSE         # Licença de uso MIT
│   └── README.md       # Documentação do projeto
├── include/
│   └── aerocontrol.h   # Definições das structs e protótipos das funções
├── src/
│   ├── hash.c          # Módulo 1: Implementação da Tabela Hash (Pessoa 1)
│   ├── fila.c          # Módulo 2: Implementação da Fila FIFO de Pouso (Pessoa 2)
│   ├── pilha.c         # Módulo 3: Implementação da Pilha LIFO da Torre (Pessoa 3)
│   └── main.c          # Módulo 4: Executável principal e demonstração (Pessoa 4)
├── .gitignore          # Arquivos ignorados pelo Git
└── Makefile            # Automação da compilação otimizada
```

## Compilação e Execução

### Pré-requisitos
- **GCC** e **Make** instalados no sistema.

### Comandos
- **Compilar o projeto:** `make`
- **Executar o programa:** `./aerocontrol`
- **Limpar arquivos compilados:** `make clean`

## Contribuição e Autores

Este projeto foi desenvolvido como parte das atividades acadêmicas do curso de Sistemas de Informação na **Universidade Federal de Alagoas (UFAL)**. 

Desenvolvido com dedicação por:
* **Jhonatan Mickael** — [*jhonatanmickael*](https://github.com/jhonatanmickael)
* **Maximus Eduardo** — [*sumixaM-Eduardo*](https://github.com/sumixaM-Eduardo)
* **Cauet Remigio** — [*cauergss*](https://github.com/cauergss)
* **Roger** — 
---