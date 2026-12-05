#ifndef AVLTREE_H
#define AVLTREE_H

  // código tirado do material disponibilizado pelo professor

  typedef struct{
    int tamanho;
    int inicio; /* a chave de ordenacao */
    struct NoAVL *esq; /* subarvore esquerda */
    struct NoAVL *dir; /* subarvore direita */
    int altura; /* <-- NOVIDADE da AVL */
  } NoAVL;

  int fatorBalanceamento(NoAVL *n);
  NoAVL * criarNo(int tamanho);
  void atualizarAltura(NoAVL *n);
  NoAVL * rotacaoDireita(NoAVL *y);
  NoAVL * rotacaoEsquerda(NoAVL *x);
  NoAVL *rebalancear(NoAVL *no);
  int maior(int a, int b);
  int altura(NoAVL *n);
  NoAVL * menorNo(NoAVL *no);
  void liberar(NoAVL *raiz);
  NoAVL * inserirAV(NoAVL *raiz, int tamanho);
  NoAVL * remover(NoAVL *raiz, int tamanho);
  NoAVL *buscarAVL(NoAVL *raiz, int chave);
#endif