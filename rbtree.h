#ifndef RBTREE_H
#define RBTREE_H

// implementação da arvore foi tirada do material disponibilizado pelo professor
  
typedef enum { VERMELHO, PRETO } Cor;

typedef struct NoRBT{
  int tamanhoID;
  int posicao;
  Cor cor;
  struct NoRBT *esq, *dir, *pai;
} NoRBT;

typedef struct ArvoreRBT{
  NoRBT *raiz;
  NoRBT *nil; 
} ArvoreRBT;

// faz o percurso posOrdem a partir de um no especifico
void posOrdemExc(NoRBT *no, NoRBT *nil);
// rotacao RBB a esquerda
void rot_esquerda(ArvoreRBT *a, NoRBT *x);
// rotacao RBB a direita
void rot_direita(ArvoreRBT *a, NoRBT *x);
// restaura as propriedades da Árvore Rubro-Negra após a inserção de um novo nó
void corrigir_insercao(ArvoreRBT *a, NoRBT *z);
// aloca arvore
ArvoreRBT *criar_arvoreRBT();
// desaloca arvore
void desalocarArvoreRBT(ArvoreRBT *a);
// insere especificamente uma posicao (funcao de busca de posicoes é diferente de vagas)
void inserirPosicao(ArvoreRBT *Posicoes, int posicao, int id);
// insere especificamente uma vaga (funcao de busca de vagas é diferente de posicoes)
void inserirVaga(ArvoreRBT *Vagas, int inicio, int tamanho);
// Restaura as propriedades da Árvore Rubro-Negra após a remoção (RB-DELETE-FIXUP)
void corrigir_remocao(ArvoreRBT *a, NoRBT *x);
// faz o reencadeamento de ponteiros para substituir uma subárvore enraizada em vitima por outra subárvore enraizada em troca
void rbTransplante(ArvoreRBT *a, NoRBT *vitima, NoRBT *troca);
// Remove o nó com a posicao especificada da árvore (RB-DELETE)
void removerGeral(ArvoreRBT *a, NoRBT *z);
// remove especificamente uma vaga (funcao de busca de vagas é diferente de posicoes)
void removerVaga(ArvoreRBT *Vagas, int tamanho, int inicio);
// remove especificamente uma posicao (funcao de busca de posicoes é diferente de vagas)
void removerPosicao(ArvoreRBT *Posicoes, int inicio);
// busca a menor vaga compativel com o carro, (se retornar nil, arvore vazia ou sem vagas compativeis)
NoRBT *menorVaga(NoRBT *nil, NoRBT *raiz, int tamanho);
// busca a vaga de desejo (se retornar nil, arvore vazia ou sem vaga procurada)
NoRBT *buscaVaga(NoRBT *nil, NoRBT *raiz, int tamanho, int inicio);
// busca a vaga de posicao de desejo (se retornar nil, arvore vazia ou sem posicao procurada)
NoRBT *buscaPosicao(NoRBT *nil, NoRBT *raiz, int inicio);
#endif
