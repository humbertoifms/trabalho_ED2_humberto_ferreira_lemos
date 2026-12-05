#ifndef RBTREE_H
#define RBTREE_H

  // código tirado do material disponibilizado pelo professor
  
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

  void posOrdemExc(No *no, No *nil);
  void rot_esquerda(Arvore *a, No *x);
  void rot_direita(Arvore *a, No *x);
  void corrigir_insercao(Arvore *a, No *z);

  //--------------------------------

  Arvore *criar_arvore();
  void desalocarArvore(Arvore *a);
  No *buscar(Arvore *a, int k);
  void inserir(Arvore *a, int k);
#endif