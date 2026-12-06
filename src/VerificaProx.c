#include <stdio.h>
#include <stdlib.h>
#include "VerificaProx.h"
#include "Hash.h"
#include "RBTree.h"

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

void verificaProximos(NoH *carro, ArvoreRBT *Posicoes, ArvoreRBT *Vagas){
  if(carro->estado == A){
    printf("Carro nao estacionado\n");
    return;
  }
  NoRBT *x = buscaPosicao(Posicoes, carro->inicio);
  NoRBT *antes = verificaAntes(x, Posicoes);
  NoRBT *y = verificaDepois(x, Posicoes);
  NoRBT *depois = verificaDepois(y, Posicoes);

  int h = x->posicao - antes->posicao;
  int g = depois->posicao - y->posicao;

  NoRBT *VagaUm = buscaVaga(Vagas, h, antes->posicao);
  NoRBT *VagaDois = buscaVaga(Vagas, g, y->posicao);

  if(VagaUm != Vagas->nil && VagaDois != Vagas->nil){
    removerPosicao(Posicoes, x->posicao);
    removerPosicao(Posicoes, y->posicao);

    removerVaga(Vagas, VagaUm->tamanhoID, VagaUm->posicao);
    removerVaga(Vagas, VagaDois->tamanhoID, VagaDois->posicao);

    inserirVaga(Vagas, antes->posicao, (depois->posicao - antes->posicao));
  }else if(VagaUm != Vagas->nil) {
    removerPosicao(Posicoes, x->posicao);

    removerVaga(Vagas, VagaUm->tamanhoID, VagaUm->posicao);

    inserirVaga(Vagas, antes->posicao, (y->posicao - antes->posicao));
  }else if(VagaDois != Vagas->nil) {
    removerPosicao(Posicoes, y->posicao);

    removerVaga(Vagas, VagaDois->tamanhoID, VagaDois->posicao);
    
    inserirVaga(Vagas, x->posicao, (depois->posicao - x->posicao));
  }else {
    inserirVaga(Vagas, x->posicao, (y->posicao - x->posicao));
  }
}