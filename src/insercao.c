#include <stdio.h>
#include <stdlib.h>
#include "insercao.h"
#include "rbtree.h"
#include "tabela_hash.h"

void inserirCarro(NoH *Carro, ArvoreRBT *Vagas, ArvoreRBT *Posicoes){
  NoRBT *x = menorVaga(Vagas->nil, Vagas->raiz, Carro->tamanho);
  if(x == Vagas->nil){
    printf("\nNao ha vagas para o carro, enfileirando...\n");
  }else{
    if (x->tamanhoID != Carro->tamanho){
      int novaPosicao = x->posicao + Carro->tamanho;
      inserirPosicao(Posicoes, novaPosicao, -1);
      inserirVaga(Vagas, novaPosicao, (x->tamanhoID - (novaPosicao - x->posicao)));
    } // if revisado

    NoRBT *y = buscaPosicao(Posicoes->nil, Posicoes->raiz, x->posicao);
    y->tamanhoID = Carro->id;
    Carro->inicio = y->posicao;
    Carro->estado = E;
    removerVaga(Vagas, x->tamanhoID, x->posicao);
  } // revisado
}
