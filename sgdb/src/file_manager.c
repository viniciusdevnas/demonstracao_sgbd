/*
 * file_manager.c
 *
 * Created on: 29 de nov. de 2025
 * Author: vn092
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "filemanager.h"

#define META_SUFFIX ".meta"

static void carregar_metadados(ArquivoDados *ad) {
    char meta_file[300];
    sprintf(meta_file, "%s%s", ad->nome_arquivo, META_SUFFIX);

    FILE *mf = fopen(meta_file, "rb");

    if (!mf) {
        mf = fopen(meta_file, "wb");
        if (!mf) {
            printf("⚠️ Erro ao criar %s. Usando 0.\n", meta_file);
            ad->numero_registros = 0;
            return;
        }

        ad->numero_registros = 0;
        fwrite(&ad->numero_registros, sizeof(long), 1, mf);
        fclose(mf);
        return;
    }

    if (fread(&ad->numero_registros, sizeof(long), 1, mf) != 1) {
        printf("⚠️ %s corrompido. Usando 0.\n", meta_file);
        ad->numero_registros = 0;
    }

    fclose(mf);
}

static void salvar_metadados(ArquivoDados *ad) {
    if (!ad) return;

    char meta_file[300];
    sprintf(meta_file, "%s%s", ad->nome_arquivo, META_SUFFIX);

    FILE *mf = fopen(meta_file, "wb");
    if (!mf) {
        printf("🚨 CRÍTICO: Não foi possível salvar %s\n", meta_file);
        return;
    }

    if (fwrite(&ad->numero_registros, sizeof(long), 1, mf) != 1) {
        printf("🚨 CRÍTICO: Falha ao escrever %s (disco cheio?)\n", meta_file);
        fclose(mf);
        return;
    }

    fflush(mf);
    fclose(mf);
}

ArquivoDados *abrir_arqDados(const char *nomeArquivo, int tamanho_registro) {
    if (!nomeArquivo || tamanho_registro <= 0)
        return NULL;

    ArquivoDados *ad = malloc(sizeof(ArquivoDados));
    if (!ad) return NULL;

    strcpy(ad->nome_arquivo, nomeArquivo);
    ad->tamanho_registro = tamanho_registro;

    ad->arquivo = fopen(nomeArquivo, "r+b");

    if (!ad->arquivo) {
        ad->arquivo = fopen(nomeArquivo, "w+b");
        if (!ad->arquivo) {
            free(ad);
            return NULL;
        }
    }

    carregar_metadados(ad);

    return ad;
}

void fechar_arquivoDados(ArquivoDados *ad) {
    if (!ad) return;

    salvar_metadados(ad);

    if (ad->arquivo)
        fclose(ad->arquivo);

    free(ad);
}

long escrever_registro(ArquivoDados *ad, void *registro) {
    if (!ad || !ad->arquivo || !registro)
        return -1;

    long offset = ad->numero_registros * ad->tamanho_registro;

    if (fseek(ad->arquivo, offset, SEEK_SET) != 0)
        return -1;

    if (fwrite(registro, ad->tamanho_registro, 1, ad->arquivo) != 1)
        return -1;

    fflush(ad->arquivo);

    ad->numero_registros++;

    return offset;
}

int ler_registro(ArquivoDados *ad, long offset, void *buffer) {
    if (!ad || !ad->arquivo || !buffer)
        return 0;

    long max_offset = ad->numero_registros * ad->tamanho_registro;

    if (offset < 0 || offset >= max_offset)
        return 0;

    if (fseek(ad->arquivo, offset, SEEK_SET) != 0)
        return 0;

    return (fread(buffer, ad->tamanho_registro, 1, ad->arquivo) == 1);
}

int atualizar_registro(ArquivoDados *ad, long offset, void *registro) {
    if (!ad || !ad->arquivo || !registro)
        return -1;

    long max_offset = ad->numero_registros * ad->tamanho_registro;

    if (offset < 0 || offset >= max_offset)
        return -1;

    if (fseek(ad->arquivo, offset, SEEK_SET) != 0)
        return -1;

    if (fwrite(registro, ad->tamanho_registro, 1, ad->arquivo) != 1)
        return -1;

    fflush(ad->arquivo);

    return 0;
}

int get_num_records(ArquivoDados *ad) {
    if (!ad) {
        fprintf(stderr, "get_num_records(): ad == NULL\n");
        return 0;
    }

    if (ad->numero_registros < 0) {
        fprintf(stderr, "get_num_records(): numero_registros inválido\n");
        return 0;
    }

    return ad->numero_registros;
}
