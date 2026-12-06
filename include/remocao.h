#ifndef REMOCAO_H
#define REMOCAO_H
#include "rbtree.h"
#include "tabela_hash.h"

  NoRBT *verificaAntes(NoRBT *y, ArvoreRBT *a);
  // retorna a pos depois de y
  NoRBT *verificaDepois(NoRBT *y, ArvoreRBT *a);
  void removerCarro(NoH *carro, ArvoreRBT *Posicoes, ArvoreRBT *Vagas);
#endif