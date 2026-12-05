#ifndef VEREIFICAPROX_H
#define VEREIFICAPROX_H

NoAVL *buscaAnterior(int tamanhoY, NoAVL *raiz);
int buscaPosterior(int posicao, NoAVL *raiz);

// Se 1 anterior é vago
int verificaAnterior(NoRBT *y, NoAVL *raiz);

// Se 1 posterior é vago
int verificaPosterior(NoRBT *y, NoAVL *raiz, Arvore *a);

#endif