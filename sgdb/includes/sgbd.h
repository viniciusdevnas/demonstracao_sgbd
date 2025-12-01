/*
 * arvoreB.h
 *
 *  Created on: 29 de nov. de 2025
 *      Author: vn092
 */

#ifndef INCLUDES_SGBD_H_
#define INCLUDES_SGBD_H_

typedef struct {
    int chave;     // ID do funcionário
    long offset;   // posição no arquivo funcionario.dat
} EntradaIndice;

typedef struct BTreeNode {
    int t; //fator de ramificacao da arvore --numero minimo que tpdps, exceto a raiz deve ter
    int leaf; //se e folha ou não
    int n; //numero de chaves guardadas

    EntradaIndice *keys;     // (id → offset)
    struct BTreeNode **C;
} BTreeNode;


#endif /* INCLUDES_SGBD_H_ */
