#ifndef RBTREE_H
#define RBTREE_H

  // código tirado do material disponibilizado pelo professor
  
  typedef enum { VERMELHO, PRETO } Cor;

  typedef struct NoRBT{
    int tamanhoID;
    int posicao;
    Cor cor;
    NoRBT *esq, *dir, *pai;
  } NoRBT;
  
  typedef struct ArvoreRBT{
    NoRBT *raiz;
    NoRBT *nil; 
  } ArvoreRBT;

void posOrdemExc(NoRBT *no, NoRBT *nil);
void rot_esquerda(ArvoreRBT *a, NoRBT *x);
void rot_direita(ArvoreRBT *a, NoRBT *x);
void corrigir_insercao(ArvoreRBT *a, NoRBT *z);

//--------------------------------

ArvoreRBT *criar_arvoreRBT();
void desalocarArvoreRBT(ArvoreRBT *a);
NoRBT *buscaPosicao(ArvoreRBT *Posicoes, int inicio);
void inserirPosicao(ArvoreRBT *Posicoes, int posicao, int id);

void inserirVaga(ArvoreRBT *Vagas, int inicio, int tamanho);

NoRBT *minimo(ArvoreRBT *a, NoRBT *x);

// Restaura as propriedades da Árvore Rubro-Negra após a remoção (RB-DELETE-FIXUP)
void corrigir_remocao(ArvoreRBT *a, NoRBT *x);

void rbTransplante(ArvoreRBT *a, NoRBT *vitima, NoRBT *troca);
// Remove o nó com a posicao especificada da árvore (RB-DELETE)
void removerGeral(ArvoreRBT *a, NoRBT *z);
void removerVaga(ArvoreRBT *Vagas, int tamanho, int inicio);
void removerPosicao(ArvoreRBT *Posicoes, int inicio);
// se retornar nil, arvore vazia
NoRBT *menorVaga(ArvoreRBT *Vagas, NoRBT *raiz, int tamanho);
NoRBT * buscaVaga(ArvoreRBT *Vagas, int tamanho, int inicio);
#endif