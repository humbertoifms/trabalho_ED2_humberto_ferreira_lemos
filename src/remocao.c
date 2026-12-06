#include <stdio.h>
#include <stdlib.h>
#include "remocao.h"
#include "rbtree.h"
#include "tabela_hash.h"

// retorna a pos antes de y
NoRBT *verificaAntes(NoRBT *y, ArvoreRBT *a) {
  if(y->esq != a->nil) return y->esq;
  if(y->pai->dir == y) return y->pai;
  return y;
}

// retorna a pos depois de y
NoRBT *verificaDepois(NoRBT *y, ArvoreRBT *a){
  if(y->dir != a->nil) return y->dir;
  if(y->pai->esq == y) return y->pai;
  if(y->pai->pai->esq == y->pai) return y->pai->pai;
  return y;
}

void removerCarro(NoH *Carro, ArvoreRBT *Posicoes, ArvoreRBT *Vagas){
  if (Carro == NULL) {
    printf("\nVeiculo nao encontrado!\n");
    return;
  }
  if(Carro->estado == A){
    printf("\nCarro nao estacionado\n");
    return;
  }
  NoRBT *x = buscaPosicao(Posicoes->nil, Posicoes->raiz, Carro->inicio);
  NoRBT *antes = verificaAntes(x, Posicoes);
  NoRBT *y = verificaDepois(x, Posicoes);
  NoRBT *depois = verificaDepois(y, Posicoes);
  int h = 0;
  int g = 0; 
  NoRBT *VagaUm = Vagas->nil;
  NoRBT *VagaDois = Vagas->nil;

  if(antes != Posicoes->nil){
    h = x->posicao - antes->posicao;
    VagaUm = buscaVaga(Vagas->nil, Vagas->raiz, h, antes->posicao);
  }
  if(depois != Posicoes->nil){
    g = depois->posicao - y->posicao;
    VagaDois = buscaVaga(Vagas->nil,Vagas->raiz, g, y->posicao);
  }

  if(VagaUm != Vagas->nil && VagaDois != Vagas->nil){
    removerVaga(Vagas, VagaUm->tamanhoID, VagaUm->posicao);
    removerVaga(Vagas, VagaDois->tamanhoID, VagaDois->posicao);

    inserirVaga(Vagas, antes->posicao, (depois->posicao - antes->posicao));

    removerPosicao(Posicoes, x->posicao);
    removerPosicao(Posicoes, y->posicao);
  }else if(VagaUm != Vagas->nil && VagaDois == Vagas->nil) {
    removerVaga(Vagas, VagaUm->tamanhoID, VagaUm->posicao);
    inserirVaga(Vagas, antes->posicao, (y->posicao - antes->posicao));

    removerPosicao(Posicoes, x->posicao);
  }else if(VagaDois != Vagas->nil && VagaUm == Vagas->nil) {
    removerVaga(Vagas, VagaDois->tamanhoID, VagaDois->posicao);
    inserirVaga(Vagas, x->posicao, (depois->posicao - x->posicao));
    x->tamanhoID = -1;
    removerPosicao(Posicoes, y->posicao);
  }else {
    inserirVaga(Vagas, x->posicao, (y->posicao - x->posicao));
    x->tamanhoID = -1;
  }
}