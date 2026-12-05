#include <stdio.h>
#include <stdlib.h>
#include "VerificaProx.h"
#include "AVLTree.h"
#include "RBTree.h"

NoAVL *buscaAnterior(int tamanhoY, NoAVL *raiz) {
  if(tamanhoY < raiz->inicio) {
    busca(tamanhoY, raiz->esq);
  }else return raiz;
}

int buscaPosterior(int posicao, NoAVL *raiz){
  while (raiz != NULL) {
    if (posicao == raiz->inicio) return 1;
    if (posicao < raiz->inicio) raiz = raiz->esq;
    else raiz = raiz->dir;
  }
  return 0;
}

// Se 1 anterior é vago
int verificaAnterior(NoRBT *y, NoAVL *raiz) {
  NoAVL *x = busca(y->posicao, raiz);
  if(x->inicio + x->tamanho == y->posicao) {
    return 1;
  }else {
    return 0;
  }
}

// Se 1 posterior é vago
int verificaPosterior(NoRBT *y, NoAVL *raiz, Arvore *a){
  if(y->dir != a->nil){
    return (buscarPosterior(y->dir->posicao, raiz));
  }
  if(y->pai->esq == y){
    return (buscarPosterior(y->pai->esq->posicao, raiz));
  }
  if(y->pai->pai->esq == y->pai){
    return (buscarPosterior(y->pai->pai->esq->posicao, raiz));
  }
  return 0;
}