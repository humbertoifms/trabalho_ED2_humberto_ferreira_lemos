#include <stdio.h>
#include <stdlib.h>
#include "RBTree.h"

// código tirado do material disponibilizado pelo professor

void posOrdemExc(NoRBT *no, NoRBT *nil) {
  if(no != nil) {
    posOrdemExc(no->esq, nil);
    posOrdemExc(no->dir, nil);
    free(no);
  }
}

void rot_esquerda(Arvore *a, NoRBT *x) {
  NoRBT *y = x->dir;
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

void rot_direita(Arvore *a, NoRBT *x) {
  NoRBT *y = x->esq;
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


void corrigir_insercao(Arvore *a, NoRBT *z) {
  while(z->pai->cor == VERMELHO) {
    if(z->pai == z->pai->pai->esq) {
      NoRBT *tio = z->pai->pai->dir;
      if(tio->cor == VERMELHO) { // caso 1
        z->pai->cor = PRETO;
        tio->cor = PRETO;
        z->pai->pai->cor = VERMELHO;
        z = z->pai->pai;
      }else {
        if(z == z->pai->dir) { // caso 2
          z = z->pai;
          rot_esquerda(a, z);
        }
        z->pai->cor = PRETO; // caso 3
        z->pai->pai->cor = VERMELHO;
        rot_direita(a, z->pai->pai);
      }
    }else {
      NoRBT *tio = z->pai->pai->esq;
      if(tio->cor == VERMELHO) { // caso 1
        z->pai->cor = PRETO;
        tio->cor = PRETO;
        z->pai->pai->cor = VERMELHO;
        z = z->pai->pai;
      }else {
        if(z == z->pai->esq) { // caso 2
          z = z->pai;
          rot_direita(a, z);
        }
        z->pai->cor = PRETO; // caso 3
        z->pai->pai->cor = VERMELHO;
        rot_esquerda(a, z->pai->pai);
      }
    }
  }
  a->raiz->cor = PRETO;
}

//--------------------------------

Arvore *criar_arvore() {
  Arvore *a = (Arvore *)malloc(sizeof(Arvore));
  a->nil = (NoRBT *)malloc(sizeof(NoRBT));
  a->nil->cor = PRETO;
  a->raiz = a->nil;
  a->nil->dir = a->nil;
  a->nil->esq = a->nil;
  a->nil->pai = a->nil;
  return a;
}

void desalocarArvore(Arvore *a) {
  if(a == NULL) return;
  posOrdemExc(a->raiz, a->nil);
  free(a->nil);
  free(a);
}

NoRBT *buscarRB(Arvore *a, int k) {
  NoRBT *x = a->raiz;
  while(x != a->nil && x->posicao != k) {
    x = (k < x->posicao) ? x->esq : x->dir;
  }
  return (x == a->nil) ? NULL : x;
}

void inserirRB(Arvore *a, int k) {
  NoRBT *z = (NoRBT *)malloc(sizeof(NoRBT));
  NoRBT *x = a->raiz;
  NoRBT *y = a->nil;

  z->posicao = k;
  z->cor = VERMELHO;
  z->esq = a->nil;
  z->dir = a->nil;

  while(x != a->nil) {
    y = x;
    if(z->posicao < x->posicao) {
      x = x->esq;
    }else if(z->posicao > x->posicao ) {
      x = x->dir;
    }else {
      // criar logica para no duplicado
    }
  }

  z->pai = y;
  if(z->pai == a->nil) {
    a->raiz = z;
  }else if(z->posicao < y->posicao) {
    y->esq = z;
  }else {
    y->dir = z;
  }

  corrigir_insercao(a, z);
}

NoRBT *minimo(Arvore *a, NoRBT *x) {
  while(x->esq != a->nil) {
    x = x->esq;
  }
  return x;
}

// Restaura as propriedades da Árvore Rubro-Negra após a remoção (RB-DELETE-FIXUP)
void corrigir_remocao(Arvore *a, NoRBT *x) {
  while (x != a->raiz && x->cor == PRETO) {
    if (x == x->pai->esq) {
      NoRBT *w = x->pai->dir; // w é o irmão de x 

    // Caso 1: O irmão w é vermelho 
      if (w->cor == VERMELHO) {
        w->cor = PRETO;
        x->pai->cor = VERMELHO;
        rot_esquerda(a, x->pai);
        w = x->pai->dir;
      }

      // Caso 2: O irmão w é preto e ambos os filhos de w são pretos
      if (w->esq->cor == PRETO && w->dir->cor == PRETO) {
        w->cor = VERMELHO;
        x = x->pai;
      } else {
        // Caso 3: w é preto, filho esquerdo de w é vermelho e direito é preto
        if (w->dir->cor == PRETO) {
          w->esq->cor = PRETO;
          w->cor = VERMELHO;
          rot_direita(a, w);
          w = x->pai->dir;
        }

          // Caso 4: w é preto e o filho direito de w é vermelho
        w->cor = x->pai->cor;
        x->pai->cor = PRETO;
        w->dir->cor = PRETO;
        rot_esquerda(a, x->pai);
        x = a->raiz;
      }
    }else {
      // Espelhamento exato quando x é filho direito
      NoRBT *w = x->pai->esq;

      // Caso 1 (espelhado)
      if (w->cor == VERMELHO) {
        w->cor = PRETO;
        x->pai->cor = VERMELHO;
        rot_direita(a, x->pai);
        w = x->pai->esq;
      }

      // Caso 2 (espelhado)
      if (w->dir->cor == PRETO && w->esq->cor == PRETO) {
        w->cor = VERMELHO;
        x = x->pai;
      } else {
        // Caso 3 (espelhado)
        if (w->esq->cor == PRETO) {
          w->dir->cor = PRETO;
          w->cor = VERMELHO;
          rot_esquerda(a, w);
          w = x->pai->esq;
        }

        // Caso 4 (espelhado)
        w->cor = x->pai->cor;
        x->pai->cor = PRETO;
        w->esq->cor = PRETO;
        rot_direita(a, x->pai);
        x = a->raiz;
      }
    }
  }
  x->cor = PRETO;
}

void rbTransplante(Arvore *a, NoRBT *vitima, NoRBT *troca) {
  if (vitima->pai == a->nil) {
    a->raiz = troca;
  }else if(vitima == vitima->pai->esq) {
    vitima->pai->esq = troca;
  }else {
    vitima->pai->dir = troca;
  }
  troca->pai = vitima->pai;
}

// Remove o nó com a posicao especificada da árvore (RB-DELETE)
int removerArvore(Arvore *a, int chave) {
  NoRBT *z = buscar(a, chave);
  if(z == NULL || z == a->nil) {
      return 0;
  }

  NoRBT *y = z;
  NoRBT *x;
  Cor corOriginalY = y->cor;

  if(z->esq == a->nil) {
    x = z->dir;
    rbTransplante(a, z, z->dir);
  }else if(z->dir == a->nil) {
    x = z->esq;
    rbTransplante(a, z, z->esq);
  }else {
    y = minimo(a, z->dir);
    corOriginalY = y->cor;
    x = y->dir;

    if (y->pai == z) {
      x->pai = y; // Garante que x->pai aponte para y mesmo se x == a->nil
    } else {
      rbTransplante(a, y, y->dir); //substitui pelo filho a direita
      y->dir = z->dir;
      y->dir->pai = y;
    }

    rbTransplante(a, z, y);
    y->esq = z->esq;
    y->esq->pai = y;
    y->cor = z->cor;
  }

  if(corOriginalY == PRETO) {
    corrigir_remocao(a, x);
  }
  
  free(z);
  return 1;
}