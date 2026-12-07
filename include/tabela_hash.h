#ifndef TABELA_HASH_H
#define TABELA_HASH_H

typedef enum { E, A } Estado;

typedef struct NoH{
  int id, tamanho, inicio;
  Estado estado;
  struct NoH *prox;
} NoH;

typedef struct {
  int m; // Tamanho da tabela (número primo calculado a partir de L)
  struct NoH **posicoes; // Vetor dinâmico de ponteiros para listas encadeadas
} TabelaHash;
// Cria tabela has
TabelaHash *criarHash(int comprimentoVia);
// funcao hash com primo baseado na estimativa (tabela de primos pré pronta)
int funcaoHash(int id, int m);
// insere carro na tabela has (id e tamanho dado pelo usuario)
NoH *inserirHash(TabelaHash *h, int id, int tamanho);
// busca carro na tabela hash filtrando pelo id
NoH *buscarHash(TabelaHash *h, int id);
// remove carro da tabela hash filtrando pelo id
int removerHash(TabelaHash *h, int id);
// desaloca a tabela do parametro
void desalocarHash(TabelaHash *h);

#endif