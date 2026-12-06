#include <stdio.h>
#include <stdlib.h>
#include "insercao.h"
#include "rbtree.h"
#include "remocao.h"
#include "tabela_hash.h"
#include "fila.h"
#include "menu.h"

void exibirFila(TabelaHash *h) {
  if (h == NULL) {
    printf("\nFila de espera não existe:\n");
    return;
  }
  int cond = 0;
  printf("\nFila de espera:\n");
  for (int i = 0; i < h->m; i++) {
    NoH *atual = h->posicoes[i];
    while (atual != NULL) {
      if (atual->estado == A){
        cond++;
        printf("[id: %d | %.2fm] ", atual->id, ((float)atual->tamanho) / 100.0);
      }
      atual = atual->prox;
    }
  }
  if (cond == 0) printf("[vazia]\n\n");
  printf("\n");
}

void inserirFila(TabelaHash *h, ArvoreRBT *Vagas, ArvoreRBT *Posicoes) {
  int cond;
  if (h == NULL) return;
  for (int i = 0; i < h->m; i++) {
    NoH *atual = h->posicoes[i];
    while (atual != NULL) {
      if(atual->estado == A){
        NoRBT *x = menorVaga(Vagas->nil, Vagas->raiz, atual->tamanho);
        if (x != Vagas->nil){
          printf("\nEstacionamento possivel!\n veiculo             vaga\n[%d %.2f] ---> [livre %.2fm]\nDeseja estacionar?\n\t1-Sim\n\t2-Nao\n\n> ", atual->id, ((float)atual->tamanho) / 100.0, ((float)x->tamanhoID)/100);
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
      printf("[livre %2.fm] ", ((float)(y->posicao - x->posicao))/100.0);
    }else if(x->tamanhoID == -2){
      return;
    }else printf("[%d %2.fm] ", x->tamanhoID, ((float)(y->posicao - x->posicao))/100.0);
    
    imprimirArvore(Posicoes, x->dir);
  }
}

int tamanhoTotal(TabelaHash *h){
  int soma = 0;
  if (h == NULL) return 0;
  for (int i = 0; i < h->m; i++) {
    NoH *atual = h->posicoes[i];
    while (atual != NULL) {
      if (atual->estado == E) soma = soma + atual->tamanho;
      atual = atual->prox;
    }
  }
  return soma;
}