#ifndef INSERCAO_H
#define INSERCAO_H
#include "rbtree.h"
#include "tabela_hash.h"

// insere o carro no inicio da vaga
void inserirCarro(NoH *Carro, ArvoreRBT *Vagas, ArvoreRBT *Posicoes);

#endif