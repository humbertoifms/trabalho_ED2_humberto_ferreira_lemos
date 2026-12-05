#ifndef RBTREE_H
#define RBTREE_H

  typedef enum { VERMELHO, PRETO } Cor;
  
  typedef struct No {
  int chave;
  Cor cor;
  struct No *esq, *dir, *pai;
  } No;
  
  typedef struct Arvore{
  No *raiz;
  No *nil; 
  } Arvore;

  Arvore *criar_arvore();
  No *buscar(Arvore *a, int k);
  
  void rot_esquerda(Arvore *a, No *x);
  void rot_direita(Arvore *a, No *x);
  void corrigir_insercao(Arvore *a, No *z);
  
#endif