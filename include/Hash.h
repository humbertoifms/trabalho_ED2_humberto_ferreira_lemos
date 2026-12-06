#ifndef HASH_H
#define HASH_H

typedef enum { E, A } Estado;

typedef struct{
  int id, tamanho, inicio;
  NoH *prox;
  Estado estado;
} NoH;

#endif