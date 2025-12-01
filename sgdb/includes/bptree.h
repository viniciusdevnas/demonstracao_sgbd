/*
 * funcionario.h
 *
 *  Created on: 29 de nov. de 2025
 *      Author: vn092
 */

#ifndef INCLUDES_BPTREE_H_
#define INCLUDES_BPTREE_H_

#include <stdio.h>
//offset e a posicao do registro no arquivo em bytes
typedef long Offset; // offset no arquivo de dados

typedef struct BPTree BPTree;

// Inicializa/abre índice B+ Tree
BPTree* bpt_abrir(const char *nomeArquivo, int ordem);

// Fecha e salva o índice
void bpt_fechar(BPTree *tree);

// Insere par (key, offset)
int bpt_inserir(BPTree *tree, int key, Offset offset);

// Busca exatamente a key
Offset bpt_buscar(BPTree *tree, int key);

// Busca múltiplos offsets (para índices secundários)
int bpt_buscar_todos(BPTree *tree, int key, Offset *resultados, int limite_maximo);

#endif /* INCLUDES_BPTREE_H_ */
