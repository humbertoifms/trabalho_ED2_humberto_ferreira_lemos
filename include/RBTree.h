#ifndef RBTREE_H
#define RBTREE_H

  // código tirado do material disponibilizado pelo professor
  
  typedef enum { VERMELHO, PRETO } Cor;
  
  typedef struct{
  int posicao;
  int id;
  Cor cor;
  NoRBT *esq, *dir, *pai;
  } NoRBT;
  
  typedef struct{
  NoRBT *raiz;
  NoRBT *nil; 
  } Arvore;

  void posOrdemExc(NoRBT *no, NoRBT *nil);
  void rot_esquerda(Arvore *a, NoRBT *x);
  void rot_direita(Arvore *a, NoRBT *x);
  void corrigir_insercao(Arvore *a, NoRBT *z);

  //--------------------------------

  Arvore *criar_arvore();
  void desalocarArvore(Arvore *a);
  NoRBT *buscarRB(Arvore *a, int k);
  void inserirRB(Arvore *a, int k);
  NoRBT *minimo(Arvore *a, NoRBT *x);
  void corrigir_remocao(Arvore *a, NoRBT *x);
  void rbTransplante(Arvore *a, NoRBT *vitima, NoRBT *troca);
  int removerArvore(Arvore *a, int chave);
#endif