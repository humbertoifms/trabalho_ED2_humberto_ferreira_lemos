#ifndef FILA_H
#define FILA_H
#include "insercao.h"
#include "rbtree.h"
#include "remocao.h"
#include "tabela_hash.h"
#include "menu.h"

  void exibirFila(TabelaHash *h);
  void imprimirArvore(ArvoreRBT *Posicoes, NoRBT *raiz);
  int tamanhoTotal(TabelaHash *h);
  void inserirFila(TabelaHash *h, ArvoreRBT *Vagas, ArvoreRBT *Posicoes);
  
#endif