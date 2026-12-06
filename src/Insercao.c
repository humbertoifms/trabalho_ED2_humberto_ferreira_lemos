#include <stdio.h>
#include <stdlib.h>
#include "insercao.h"
#include "rbtree.h"
#include "tabela_hash.h"

void inserirCarro(NoH *Carro, ArvoreRBT *Vagas, ArvoreRBT *Posicoes){
  NoRBT *x = menorVaga(Vagas, Vagas->raiz, Carro->tamanho);
  if(x == Vagas->nil){
    // Não há vagas
  }else{
    if (x->tamanhoID != Carro->tamanho){
      int novaPosicao = x->posicao + Carro->tamanho;
      inserirPosicao(Posicoes, novaPosicao, -1);
      inserirVaga(Vagas, novaPosicao, (x->tamanhoID - (novaPosicao - x->posicao)));
    }
    NoRBT *y = buscaPosicao(Posicoes, x->posicao);
    y->tamanhoID = Carro->id;
    Carro->inicio = y->posicao;
    Carro->estado = E;
    removerVaga(Vagas, x->tamanhoID, x->posicao);
  }
}