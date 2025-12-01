/*
 * record_manager.c
 *
 *  Created on: 29 de nov. de 2025
 *      Author: vn092
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "record_manager.h"
#include "filemanager.h"

// Limite inicial (pode crescer)
#define MAX_TABELAS 32

static Tabela* tabelas[MAX_TABELAS];
static int num_tabelas = 0;

// ------------------------------------------------------------
// Inicialização
// ------------------------------------------------------------
void rm_init() {
    num_tabelas = 0;
}

// ------------------------------------------------------------
// Busca tabela pelo nome
// ------------------------------------------------------------
Tabela* rm_get_tabela(const char* nome) {
    for (int i = 0; i < num_tabelas; i++) {
        if (strcmp(tabelas[i]->nome, nome) == 0) {
            return tabelas[i];
        }
    }
    return NULL;
}

// ------------------------------------------------------------
// Registrar uma tabela dinamicamente
// ------------------------------------------------------------
Tabela* rm_registrar_tabela(const char* nome, int record_size) {

    if (num_tabelas >= MAX_TABELAS) {
        printf("Erro: limite máximo de tabelas atingido.\n");
        return NULL;
    }

    // Evitar registrar 2 vezes
    Tabela* existe = rm_get_tabela(nome);
    if (existe) return existe;

    Tabela* t = malloc(sizeof(Tabela));
    if (!t) return NULL;

    strcpy(t->nome, nome);
    t->record_size = record_size;

    // Caminho do arquivo .dat
    char path[256];
    sprintf(path, "%s.dat", nome);

    t->arquivo = abrir_arqDados(path, record_size);
    if (!t->arquivo) {
        free(t);
        return NULL;
    }

    // ID autoincrement baseado no número de registros existentes
    // ID dos registros da tabela e não da tabela em si
    t->next_id = get_num_records(t->arquivo) + 1;

    tabelas[num_tabelas++] = t;
    return t;
}

// ------------------------------------------------------------
// Inserção Genérica
// Primeiro campo deve ser "int id"
// ------------------------------------------------------------
long rm_insert(const char* nome, void* registro) {

    Tabela* t = rm_get_tabela(nome);
    if (!t) {
        printf("Erro: tabela '%s' não encontrada.\n", nome);
        return -1;
    }

    // Escreve o ID na struct (primeiro campo precisa ser int!)
    *((int*)registro) = t->next_id++;

    return escrever_registro(t->arquivo, registro);
}

// ------------------------------------------------------------
// Lê registro por ID
// ------------------------------------------------------------
int rm_get_by_id(const char* nome, int id, void* out) {
    // 1. ✅ VERIFICAÇÃO BÁSICA
    if(!nome || !out || id <= 0) {
        printf("Erro: parâmetros inválidos (id=%d)\n", id);
        return -1;  // ❌ ERRO CLARO
    }

    // 2. ✅ BUSCA TABELA
    Tabela* t = rm_get_tabela(nome);
    if (!t) {
        printf("Erro: tabela '%s' não encontrada.\n", nome);
        return -1;  // ❌ ERRO CLARO
    }

    // 3. ✅ BOUNDS CHECK
    long total = get_num_records(t->arquivo);
    if(id > total) {
        printf("Erro: ID %d não existe (total: %ld)\n", id, total);
        return -1;  // ❌ ERRO CLARO
    }

    // 4. ✅ CÁLCULO SEGURO
    long offset = (id - 1LL) * t->record_size;

    // 5. ✅ LEITURA + VERIFICAÇÃO
    int leu = ler_registro(t->arquivo, offset, out);
    if(!leu) {
        printf("Erro: falha ao ler ID %d de '%s'\n", id, nome);
        return -1;  // ❌ ERRO CLARO
    }

    return 0;  // ✅ SUCESSO UNIVOCO
}

// ------------------------------------------------------------
// Finalização
// ------------------------------------------------------------
void rm_shutdown() {
    for (int i = 0; i < num_tabelas; i++) {
        fechar_arqDados(tabelas[i]->arquivo);
        free(tabelas[i]);
    }
    num_tabelas = 0;
}
