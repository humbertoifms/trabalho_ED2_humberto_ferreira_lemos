#ifndef AVLTREE_H
#define AVLTREE_H

  // código tirado do material disponibilizado pelo professor

  typedef struct No {
    int chave; /* a chave de ordenacao */
    struct No *esq; /* subarvore esquerda */
    struct No *dir; /* subarvore direita */
    int altura; /* <-- NOVIDADE da AVL */
  } No;
  
  int fatorBalanceamento(No *n);
  No * criarNo(int chave);
  void atualizarAltura(No *n);
  No * rotacaoDireita(No *y);
  No * rotacaoEsquerda(No *x);
  No *rebalancear(No *no);
  int maior(int a, int b);
  int altura(No *n);
  No * menorNo(No *no);
  void liberar(No *raiz);
  No * inserir(No *raiz, int chave);
  No * remover(No *raiz, int chave);
#endif