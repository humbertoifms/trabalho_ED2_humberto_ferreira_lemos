#ifndef TABELA_HASH_H
#define TABELA_HASH_H

typedef enum { E, A } Estado;

typedef struct{
  int id, tamanho, inicio;
  NoH *prox;
  Estado estado;
} NoH;

#endif