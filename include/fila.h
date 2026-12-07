#ifndef FILA_H
#define FILA_H
#include "rbtree.h"
#include "tabela_hash.h"

// percorre a hash e mostra veiculos na fila de espera
void exibirFila(TabelaHash *h);
// imprime a via exibindo todas as vagas e carros dentro da mesma
void imprimirArvore(ArvoreRBT *Posicoes, NoRBT *raiz);
// percorre a hash somando o tamanho de todos os carros estacionados
int tamanhoTotal(TabelaHash *h);
// informa o usuario que um determinado carro da fila de espera pode ser estacionado
void inserirFila(TabelaHash *h, ArvoreRBT *Vagas, ArvoreRBT *Posicoes);

#endif