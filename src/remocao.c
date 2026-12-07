#include <stdio.h>
#include <stdlib.h>
#include "remocao.h"
#include "rbtree.h"
#include "tabela_hash.h"

// se no->dir existir
NoRBT *verificaDepoisDecida(ArvoreRBT *Posicoes, NoRBT *no){
  if(no->esq != Posicoes->nil) return verificaDepoisDecida(Posicoes, no->esq);
  return no;
}
NoRBT *verificaAntesDecida(ArvoreRBT *Posicoes, NoRBT *no){
  if(no->dir != Posicoes->nil) return verificaAntesDecida(Posicoes, no->dir);
  return no;
}

NoRBT *verificaAntesSubida(ArvoreRBT *Posicoes, NoRBT *no){
  NoRBT *atual = no->pai;
  if(atual == Posicoes->nil) return Posicoes->nil;
  if(atual->esq == no) return verificaAntesSubida(Posicoes, atual);
  return atual;
}
NoRBT *verificaDepoisSubida(ArvoreRBT *Posicoes, NoRBT *no){
  NoRBT *atual = no->pai;
  if(atual == Posicoes->nil) return Posicoes->nil;
  if(atual->dir == no) return verificaDepoisSubida(Posicoes, atual);
  return atual;
}

// retorna a pos antes de y
NoRBT *verificaAntes(ArvoreRBT *Posicoes, NoRBT *no) {
  if(no == Posicoes->nil) return Posicoes->nil;
  if(no->esq != Posicoes->nil) return verificaAntesDecida(Posicoes, no->esq);
  return verificaAntesSubida(Posicoes, no);
}
// retorna a pos depois de y | se = nil ele é o ultimo
NoRBT *verificaDepois(ArvoreRBT *Posicoes, NoRBT *no){
  if(no == Posicoes->nil) return Posicoes->nil;
  if(no->dir != Posicoes->nil) return verificaDepoisDecida(Posicoes, no->dir);
  return verificaDepoisSubida(Posicoes, no);
}

void removerCarro(NoH *Carro, ArvoreRBT *Posicoes, ArvoreRBT *Vagas){
  if (Carro == NULL) {
    printf("\n\tVeiculo nao encontrado!\n");
    return;
  }
  if(Carro->estado == A){
    printf("\n\tCarro nao estacionado!\n");
    return;
  }

  NoRBT *x = buscaPosicao(Posicoes->nil, Posicoes->raiz, Carro->inicio);
  NoRBT *y = buscaPosicao(Posicoes->nil, Posicoes->raiz, (Carro->inicio + Carro->tamanho));
  NoRBT *antes = verificaAntes(Posicoes, x);
  NoRBT *depois = verificaDepois(Posicoes, y);

  NoRBT *VagaUm = Vagas->nil;
  NoRBT *VagaDois = Vagas->nil;

  if(antes == Posicoes->nil){
    antes = x;
  }else {
    VagaUm = buscaVaga(Vagas->nil, Vagas->raiz, (x->posicao - antes->posicao), antes->posicao);
  }
  if(depois == Posicoes->nil){
    depois = y;
  }else {
    VagaDois = buscaVaga(Vagas->nil,Vagas->raiz, (depois->posicao - y->posicao), y->posicao);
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