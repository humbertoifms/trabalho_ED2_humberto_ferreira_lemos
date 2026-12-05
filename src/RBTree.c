#include <stdio.h>
#include <stdlib.h>
#include "RBTree.h"

// código tirado dos slides disponibilizados pelo professor


void posOrdemExc(No *no, No *nil) {
  if(no != nil) {
    posOrdemExc(no->esq, nil);
    posOrdemExc(no->dir, nil);
    free(no);
  }
}

void rot_esquerda(Arvore *a, No *x) {
  No *y = x->dir;
  x->dir = y->esq;
  if(y->esq != a->nil) {
    y->esq->pai = x;
  } 
  y->pai = x->pai;
  if(x->pai == a->nil) {
    a->raiz = y;
  }else if(x == x->pai->esq) {
    x->pai->esq = y;
  }else {
    x->pai->dir = y;
  }
  y->esq = x;
  x->pai = y;
}

void rot_direita(Arvore *a, No *x) {
  No *y = x->esq;
  x->esq = y->dir;
  if(y->dir != a->nil) {
    y->dir->pai = x;
  } 
  y->pai = x->pai;
  if(x->pai == a->nil) {
    a->raiz = y;
  }else if(x == x->pai->dir) {
    x->pai->dir = y;
  }else {
    x->pai->esq = y;
  } 
  y->dir = x;
  x->pai = y;
}


void corrigir_insercao(Arvore *a, No *z) {
  while(z->pai->cor == VERMELHO) {
    if(z->pai == z->pai->pai->esq) {
      No *tio = z->pai->pai->dir;
      if(tio->cor == VERMELHO) { /* caso 1 */
        z->pai->cor = PRETO;
        tio->cor = PRETO;
        z->pai->pai->cor = VERMELHO;
        z = z->pai->pai;
      }else {
        if(z == z->pai->dir) { /* caso 2 */
          z = z->pai;
          rot_esquerda(a, z);
        }
        z->pai->cor = PRETO; /* caso 3 */
        z->pai->pai->cor = VERMELHO;
        rot_direita(a, z->pai->pai);
      }
    }else {
      No *tio = z->pai->pai->esq;
      if(tio->cor == VERMELHO) { /* caso 1 */
        z->pai->cor = PRETO;
        tio->cor = PRETO;
        z->pai->pai->cor = VERMELHO;
        z = z->pai->pai;
      }else {
        if(z == z->pai->esq) { /* caso 2 */
          z = z->pai;
          rot_esquerda(a, z);
        }
        z->pai->cor = PRETO; /* caso 3 */
        z->pai->pai->cor = VERMELHO;
        rot_direita(a, z->pai->pai);
      }
    }
  }
  a->raiz->cor = PRETO;
}

//--------------------------------

Arvore *criar_arvore() {
  Arvore *a = (Arvore *)malloc(sizeof(Arvore));
  a->nil = (No *)malloc(sizeof(No));
  a->nil->cor = PRETO;
  a->raiz = a->nil;
  return a;
}

void desalocarArvore(Arvore *a) {
  if(a == NULL) return;
  posOrdemExc(a->raiz, a->nil);
  free(a->nil);
  free(a);
}

No *buscar(Arvore *a, int k) {
  No *x = a->raiz;
  while(x != a->nil && x->chave != k) {
    x = (k < x->chave) ? x->esq : x->dir;
  }
  return (x == a->nil) ? NULL : x;
}

void inserir(Arvore *a, int k) {
  No *z = (No *)malloc(sizeof(No));
  z->chave = k;
  z->cor = VERMELHO;
  z->esq = a->nil;
  z->dir = a->nil;

  No *x = a->raiz;
  int found = 0;
  while(found != 1) {
    if(z->chave < x->chave && x->esq != a->nil) {
      x = x->esq;
    }else if(x->dir != a->nil) {
      x = x->dir;
    }else {
      found = 1;
    }
  }

  z->pai = x;
  if(z->pai == a->nil) {
    a->raiz = z;
  }else if(z->chave < x->chave) {
    x->esq = z;
  }else {
    x->dir = z;
  }

  corrigir_insercao(a, z);
}