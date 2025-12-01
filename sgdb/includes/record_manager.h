#ifndef RECORD_MANAGER_H
#define RECORD_MANAGER_H

#include "filemanager.h"

// Estrutura que representa uma tabela genérica
typedef struct {
    char nome[64];              // nome da tabela
    int record_size;            // tamanho fixo do registro
    ArquivoDados* arquivo;      // ponteiro para o arquivo .dat
    int next_id;                // ID autoincrement
} Tabela;

// Inicializa o gerenciador de tabelas
void rm_init();

// Registra uma tabela nova dinamicamente
Tabela* rm_registrar_tabela(const char* nome, int record_size);

// Procura tabela pelo nome
Tabela* rm_get_tabela(const char* nome);

// Insere um registro genérico (primeiro campo deve ser int id)
long rm_insert(const char* tabela, void* registro);

// Lê um registro por ID
int rm_get_by_id(const char* tabela, int id, void* out);

// Fecha todas as tabelas
void rm_shutdown();

#endif
