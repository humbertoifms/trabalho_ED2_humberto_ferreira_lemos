#include <stdio.h>
#include <stdlib.h>
#include "insercao.h"
#include "rbtree.h"
#include "remocao.h"
#include "tabela_hash.h"
#include "fila.h"

void exibirFila(TabelaHash *h) {
  printf("\nFila de espera:\n");
  if (h == NULL) return;
  for (int i = 0; i < h->m; i++) {
    NoH *atual = h->posicoes[i];
    while (atual != NULL) {
      if (atual->estado == A){
        printf("[id: %d|tam(m): %.2f] ", atual->id, ((float)atual->tamanho) / 100.0);
      }
      atual = atual->prox;
    }
  }
  printf("\n");
}

void imprimirArvore(ArvoreRBT *Posicoes, NoRBT *raiz){
  NoRBT *x = raiz;
  if(x != Posicoes->nil){
    imprimirArvore(Posicoes, x->esq);
    NoRBT *y = verificaDepois(x, Posicoes);
    if(x->tamanhoID == -1){
      printf("[livre %2.f] ", ((float)(y->posicao - x->posicao))/100.0);
    }else if(x->tamanhoID == -2){
      return;
    }else printf("[%d %2.f] ", x->tamanhoID, ((float)(y->posicao - x->posicao))/100.0);
    imprimirArvore(Posicoes, x->dir);
  }
}

int tamanhoTotal(TabelaHash *h){
  int soma = 0;
  if (h == NULL) return;
  for (int i = 0; i < h->m; i++) {
    NoH *atual = h->posicoes[i];
    while (atual != NULL) {
      if (atual->estado == E) soma = soma + atual->tamanho;
      atual = atual->prox;
    }
  }
}