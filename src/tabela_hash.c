#include <stdio.h>
#include <stdlib.h>
#include "tabela_hash.h"

int primo(int comprimentoVia) {
  int estimativa = comprimentoVia / 400; // Assumindo comprimentoVia em cm e carro médio de 400 cm | ~1 carro a cada 4m
  if (estimativa <= 20)  return 31;
  if (estimativa <= 70)  return 101;
  if (estimativa <= 350) return 509;
  return 2003;
}

int funcaoHash(int id, int m) {
  int indice = id % m;
  return indice;
}

TabelaHash *criarHash(int comprimentoVia) {
  TabelaHash *h = (TabelaHash *)malloc(sizeof(TabelaHash));
  h->m = primo(comprimentoVia);
  h->posicoes = (NoH **)calloc(h->m, sizeof(NoH *));
  return h;
}

NoH *buscarHash(TabelaHash *h, int id) {
  int pos = funcaoHash(id, h->m);
  NoH *atual = h->posicoes[pos];
  while (atual != NULL) {
    if (atual->id == id) return atual;
    atual = atual->prox;
  }
  return NULL;
}

NoH *inserirHash(TabelaHash *h, int id, int tamanho) {
  if (buscarHash(h, id) != NULL) return NULL; // Evita ID duplicado

  int pos = funcaoHash(id, h->m);
  NoH *novo = (NoH *)malloc(sizeof(NoH));
  
  novo->inicio = -1;
  novo->estado = A; // Começa como Aguardando até conseguir vaga
  novo->id = id;
  novo->tamanho = tamanho;
  novo->prox = h->posicoes[pos];
  h->posicoes[pos] = novo;
  return novo;
}

int removerHash(TabelaHash *h, int id) {
  int pos = funcaoHash(id, h->m);
  NoH *atual = h->posicoes[pos];
  NoH *ant = NULL;

  while (atual != NULL && atual->id != id) {
    ant = atual;
    atual = atual->prox;
  }
  if (atual == NULL) return 0; // Não encontrado

  if (ant == NULL) h->posicoes[pos] = atual->prox;
  else ant->prox = atual->prox;

  free(atual);
  return 1;
}

void desalocarHash(TabelaHash *h) {
  if (h == NULL) return;
  for (int i = 0; i < h->m; i++) {
    NoH *atual = h->posicoes[i];
    while (atual != NULL) {
      NoH *temp = atual->prox;
      free(atual);
      atual = temp;
    }
  }
  free(h->posicoes);
  free(h);
}