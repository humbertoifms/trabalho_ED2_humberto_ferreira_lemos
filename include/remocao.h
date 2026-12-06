#ifndef REMOCAO_H
#define REMOCAO_H

  NoRBT *verificaAntes(NoRBT *y, ArvoreRBT *a);
  // retorna a pos depois de y
  NoRBT *verificaDepois(NoRBT *y, ArvoreRBT *a);
  void removerCarro(NoH *carro, ArvoreRBT *Posicoes, ArvoreRBT *Vagas);
#endif