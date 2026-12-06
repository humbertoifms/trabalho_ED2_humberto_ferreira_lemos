#ifndef TABELA_HASH_H
#define TABELA_HASH_H

typedef enum { E, A } Estado;

typedef struct NoH{
  int id, tamanho, inicio;
  Estado estado;
  struct NoH *prox;
} NoH;

typedef struct {
  int m;         // Tamanho da tabela (número primo calculado a partir de L)
  struct NoH **posicoes; // Vetor dinâmico de ponteiros para listas encadeadas
} TabelaHash;

TabelaHash *criarHash(int comprimentoVia);
int funcaoHash(int id, int m);
NoH *inserirHash(TabelaHash *h, int id, int tamanho);
NoH *buscarHash(TabelaHash *h, int id);
int removerHash(TabelaHash *h, int id);
void desalocarHash(TabelaHash *h);

#endif