#ifndef REMOCAO_H
#define REMOCAO_H
#include "rbtree.h"
#include "tabela_hash.h"

// se no->dir existir
NoRBT *verificaDepoisDecida(ArvoreRBT *Posicoes, NoRBT *no);
NoRBT *verificaAntesDecida(ArvoreRBT *Posicoes, NoRBT *no);

NoRBT *verificaAntesSubida(ArvoreRBT *Posicoes, NoRBT *no);
NoRBT *verificaDepoisSubida(ArvoreRBT *Posicoes, NoRBT *no);

// retorna a pos antes de y
NoRBT *verificaAntes(ArvoreRBT *Posicoes, NoRBT *no);
// retorna a pos depois de y | se = nil ele é o ultimo
NoRBT *verificaDepois(ArvoreRBT *Posicoes, NoRBT *no);
// Remove o carro de Posicoes e Vagas
void removerCarro(NoH *Carro, ArvoreRBT *Posicoes, ArvoreRBT *Vagas);
#endif