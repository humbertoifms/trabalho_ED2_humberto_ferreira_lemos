#include <stdio.h>
#include <stdlib.h>
#include "insercao.h"
#include "rbtree.h"
#include "remocao.h"
#include "tabela_hash.h"
#include "fila.h"
#include "menu.h"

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

void inserirFila(TabelaHash *h, ArvoreRBT *Vagas, ArvoreRBT *Posicoes) {
  int cond;
  printf("\nFila de espera:\n");
  if (h == NULL) return;
  for (int i = 0; i < h->m; i++) {
    NoH *atual = h->posicoes[i];
    while (atual != NULL) {
      NoRBT *x = menorVaga(Vagas, Vagas->raiz, atual->tamanho);
      if (x != Vagas->nil){
        printf("O carro [id: %d|tam(m): %.2f]\nPode ser estacionado em [livre %.2f]\nDeseja estacionar?\n1-Sim\n2-Não\n\n> ", atual->id, ((float)atual->tamanho) / 100.0, ((float)x->tamanhoID)/100);
        do{
          if (scanf(" %d", &cond) != 1) {
            while (getchar() != '\n'); // Limpa o buffer caso digitem letra
            cond = -1;
          }
        }while(verificaOpcoes(1, 2, cond) == 0);
        if(cond == 1){
          inserirCarro(atual, Vagas, Posicoes);
        }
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