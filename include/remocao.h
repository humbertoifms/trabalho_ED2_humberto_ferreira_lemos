#ifndef REMOCAO_H
#define REMOCAO_H
#include "rbtree.h"
#include "tabela_hash.h"

// Desce para os filhos da esquerda (o maior mais proximo de NoRBT *no)
NoRBT *verificaDepoisDecida(ArvoreRBT *Posicoes, NoRBT *no);
// Desce para os filhos da direita (o menor mais proximo de NoRBT *no)
NoRBT *verificaAntesDecida(ArvoreRBT *Posicoes, NoRBT *no);
// Sobe para os pais ate achar o pai a esquerda (o menor mais proximo de NoRBT *no)
NoRBT *verificaAntesSubida(ArvoreRBT *Posicoes, NoRBT *no);
// Sobe para os pais ate achar o pai a direita (o menor mais proximo de NoRBT *no)
NoRBT *verificaDepoisSubida(ArvoreRBT *Posicoes, NoRBT *no);

// retorna a pos antes de y
NoRBT *verificaAntes(ArvoreRBT *Posicoes, NoRBT *no);
// retorna a pos depois de y | se = nil ele é o ultimo
NoRBT *verificaDepois(ArvoreRBT *Posicoes, NoRBT *no);
// Remove o carro de Posicoes e Vagas
void removerCarro(NoH *Carro, ArvoreRBT *Posicoes, ArvoreRBT *Vagas);
#endif