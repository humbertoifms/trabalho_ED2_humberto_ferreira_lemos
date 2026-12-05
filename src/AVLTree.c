#include <stdio.h>
#include <stdlib.h>
#include "AVLTree.h"

// código tirado do material disponibilizado pelo professor

int fatorBalanceamento(NoAVL *n) {
  if (n == NULL) return 0;
  return altura(n->esq) - altura(n->dir);
}

NoAVL *criarNo(int tamanho) {
  NoAVL *novo = (NoAVL *) malloc(sizeof(NoAVL));
  if (novo == NULL) {
    fprintf(stderr, "Sem memoria!\n");
    exit(EXIT_FAILURE);
  }
  novo->tamanho = tamanho;
  novo->esq = NULL;
  novo->dir = NULL;
  novo->altura = 0; /* folha tem altura 0 */
  return novo;
}

void atualizarAltura(NoAVL *n) {
  n->altura = 1 + maior(altura(n->esq),
  altura(n->dir));
}

NoAVL *rotacaoDireita(NoAVL *y) {
  NoAVL *x = y->esq; /* quem vai subir */
  NoAVL *T2 = x->dir; /* a subarvore B */
  x->dir = y; /* y desce a direita de x */
  y->esq = T2; /* B muda de pai */
  atualizarAltura(y); /* PRIMEIRO o que desceu */
  atualizarAltura(x); /* DEPOIS o que subiu */
  return x; /* x e a nova raiz */
}

NoAVL *rotacaoEsquerda(NoAVL *x) {
  NoAVL *y = x->dir; /* quem vai subir */
  NoAVL *T2 = y->esq; /* a subarvore B */
  y->esq = x; /* x desce a esquerda de y */
  x->dir = T2; /* B muda de pai */
  atualizarAltura(x); /* PRIMEIRO o que desceu */
  atualizarAltura(y); /* DEPOIS o que subiu */
  return y; /* y e a nova raiz */
}

NoAVL *rebalancear(NoAVL *no)
{
    atualizarAltura(no);

    int fb = fatorBalanceamento(no);

    if (fb > 1) {                                /* pesado a esquerda */
        if (fatorBalanceamento(no->esq) < 0)                  /* caso ED */
            no->esq = rotacaoEsquerda(no->esq);
        return rotacaoDireita(no);               /* casos EE e ED */
    }

    if (fb < -1) {                               /* pesado a direita */
        if (fatorBalanceamento(no->dir) > 0)                  /* caso DE */
            no->dir = rotacaoDireita(no->dir);
        return rotacaoEsquerda(no);              /* casos DD e DE */
    }

    return no;                                   /* ja estava equilibrado */
}

int maior(int a, int b) {
  return (a > b) ? a : b;
}

int altura(NoAVL *n) {
  if (n == NULL) return -1; /* arvore vazia */
  return n->altura; /* so LE o campo: O(1) */
}

NoAVL *menorNo(NoAVL *no)
{
    while (no != NULL && no->esq != NULL)
        no = no->esq;
    return no;
}

void liberar(NoAVL *raiz)
{
    if(raiz == NULL) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    free(raiz);
    return;
}

NoAVL *inserirAVL(NoAVL *raiz, int tamanho) {
  if (raiz == NULL)
    return criarNo(tamanho);

  if (tamanho < raiz->tamanho)
    raiz->esq = inserir(raiz->esq, tamanho);
  else if (tamanho > raiz->tamanho)
    raiz->dir = inserir(raiz->dir, tamanho);
  else
    return raiz;

  return rebalancear(raiz);
}

NoAVL *remover(NoAVL *raiz, int tamanho)
{
    if(raiz == NULL) return NULL;
    if(tamanho < raiz->tamanho) {
        raiz->esq = remover(raiz->esq, tamanho);
    }else if(tamanho > raiz->tamanho) {
        raiz->dir = remover(raiz->dir, tamanho);
    }else if(tamanho == raiz->tamanho) {
        if(raiz->esq != NULL && raiz->dir != NULL){
            NoAVL *sucessor = menorNo(raiz->dir);
            raiz->tamanho = sucessor->tamanho;
            raiz->dir = remover(raiz->dir, sucessor->tamanho);
        }else {
            NoAVL *filho = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }
    }
    return rebalancear(raiz);
}

NoAVL *buscarAVL(NoAVL *raiz, int chave) {
  while (raiz != NULL) {
    if (chave == raiz->tamanho)
      return raiz;
    if (chave < raiz->tamanho)
      raiz = raiz->esq;
    else
      raiz = raiz->dir;
  }
  return NULL;
}