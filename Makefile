##
# @file Makefile
# @brief Script de automação e compilação otimizada para o AeroControl C-Engine.
# @author Jhonatan Mickael
# @date 2026
##

# Compilador e Flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -Iinclude

# Diretórios
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

# Arquivos Fontes e Objetos
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Nome do Executável Final
TARGET = aerocontrol

# Regra Padrão
all: $(TARGET)

# Linkagem do Executável Final
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

# Compilação dos Arquivos Objeto (.o)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Criação do Diretório de Objetos Temporários
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Limpeza dos Arquivos Compilados
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean