/*
 * empresa.h
 *
 *  Created on: 29 de nov. de 2025
 *      Author: vn092
 */

#ifndef INCLUDES_FILEMANAGER_H_
#define INCLUDES_FILEMANAGER_H_

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    FILE *arquivo;              // fp -> arquivo // @suppress("Type cannot be resolved")
    char nome_arquivo[256];     // filename -> nome_arquivo
    int tamanho_registro;       // record_size -> tamanho_registro
    long numero_registros;      // num_records -> numero_registros
} ArquivoDados;
//abre arquivo de dados binario
ArquivoDados *abrir_arquivoDados(ArquivoDados *ad);

//fecha arquivo
void fechar_arquivoDados(ArquivoDados *ad);

//escreve registro (append). retorna offset
long esvrever_registro(ArquivoDados *df, void *registro);

//le registro no offset
int ler_registro(ArquivoDados *ad, long offset, void *buffer);

//atualiza registro no offset
int atualiza_registro(ArquivoDados *ad, long offset, void *registro);

//retorna a qtd de registros
long get_num_registros (ArquivoDados *ad);


#endif /* INCLUDES_FILEMANAGER_H_ */
