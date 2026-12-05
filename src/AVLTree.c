#include <stdio.h>
#include <stdlib.h>
#include "AVLTree.h"

// código tirado do material disponibilizado pelo professor

int fatorBalanceamento(No *n) {
  if (n == NULL) return 0;
  return altura(n->esq) - altura(n->dir);
}

No *criarNo(int chave) {
  No *novo = (No *) malloc(sizeof(No));
  if (novo == NULL) {
    fprintf(stderr, "Sem memoria!\n");
    exit(EXIT_FAILURE);
  }
  novo->chave = chave;
  novo->esq = NULL;
  novo->dir = NULL;
  novo->altura = 0; /* folha tem altura 0 */
  return novo;
}

void atualizarAltura(No *n) {
  n->altura = 1 + maior(altura(n->esq),
  altura(n->dir));
}

No *rotacaoDireita(No *y) {
  No *x = y->esq; /* quem vai subir */
  No *T2 = x->dir; /* a subarvore B */
  x->dir = y; /* y desce a direita de x */
  y->esq = T2; /* B muda de pai */
  atualizarAltura(y); /* PRIMEIRO o que desceu */
  atualizarAltura(x); /* DEPOIS o que subiu */
  return x; /* x e a nova raiz */
}

No *rotacaoEsquerda(No *x) {
  No *y = x->dir; /* quem vai subir */
  No *T2 = y->esq; /* a subarvore B */
  y->esq = x; /* x desce a esquerda de y */
  x->dir = T2; /* B muda de pai */
  atualizarAltura(x); /* PRIMEIRO o que desceu */
  atualizarAltura(y); /* DEPOIS o que subiu */
  return y; /* y e a nova raiz */
}

No *rebalancear(No *no)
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

int altura(No *n) {
  if (n == NULL) return -1; /* arvore vazia */
  return n->altura; /* so LE o campo: O(1) */
}

No *menorNo(No *no)
{
    while (no != NULL && no->esq != NULL)
        no = no->esq;
    return no;
}

void liberar(No *raiz)
{
    if(raiz == NULL) return;
    liberar(raiz->esq);
    liberar(raiz->dir);
    free(raiz);
    return;
}

No *inserir(No *raiz, int chave) {
  if (raiz == NULL)
    return criarNo(chave);

  if (chave < raiz->chave)
    raiz->esq = inserir(raiz->esq, chave);
  else if (chave > raiz->chave)
    raiz->dir = inserir(raiz->dir, chave);
  else
    return raiz;

  return rebalancear(raiz);
}

No *remover(No *raiz, int chave)
{
    if(raiz == NULL) return NULL;
    if(chave < raiz->chave) {
        raiz->esq = remover(raiz->esq, chave);
    }else if(chave > raiz->chave) {
        raiz->dir = remover(raiz->dir, chave);
    }else if(chave == raiz->chave) {
        if(raiz->esq != NULL && raiz->dir != NULL){
            No *sucessor = menorNo(raiz->dir);
            raiz->chave = sucessor->chave;
            raiz->dir = remover(raiz->dir, sucessor->chave);
        }else {
            No *filho = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }
    }
    return rebalancear(raiz);
}
