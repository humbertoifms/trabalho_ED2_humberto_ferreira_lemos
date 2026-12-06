#include <stdio.h>
#include <stdlib.h>
#include "insercao.h"
#include "rbtree.h"
#include "remocao.h"
#include "tabela_hash.h"
#include "fila.h"

int main() {
  if (inicio() == 2) {
    printf("Encerrando o sistema...\n");
    return 0;
  }

  int comprimentoVia = lerTamanhoVia();
  ArvoreRBT *Vagas = criar_arvoreRBT();
  ArvoreRBT *Posicoes = criar_arvoreRBT();
  TabelaHash *Hash = criarHash(comprimentoVia);

  // Estado inicial da via
  inserirVaga(Vagas, 0, comprimentoVia);
  inserirPosicao(Posicoes, 0, -1);
  inserirPosicao(Posicoes, comprimentoVia, -2);

  int opcao;
  do {
    opcao = menu();
    switch (opcao) {
      case 1: {
        int id, tamanho;
        lerDadosChegada(&id, &tamanho);
        NoH *carro = inserirHash(Hash, id, tamanho);
        inserirCarro(carro, Vagas, Posicoes);
      }
      case 2: {
        int id = lerIdVeiculo();
        NoH *carro = buscarHash(Hash, id);
        removerCarro(carro, Posicoes, Vagas);
        // 3. Percorre a Fila de Espera para realocar carros que caibam nas novas vagas
        break;
      }
      case 3: {
        int id = lerIdVeiculo();
        NoH *c = buscarHash(Hash, id);
        if (c == NULL) printf("Veiculo id: %d nao encontrado.\n", id);
        else if (c->estado == E) printf("Veiculo id: %d estacionado na posicao %d (tam(m) %.2f).\n", c->id, c->inicio, ((float)c->tamanho)/100.0);
        else printf("Veiculo %d esta na fila de espera (tam(m) %.2f).\n", c->id, ((float)c->tamanho)/100.0);
        break;
      }
      case 4:
        int porcentagem = tamanhoTotal(Hash);
        porcentagem = ((comprimentoVia - porcentagem)/porcentagem)*100;
        porcentagem = 100 - porcentagem;
        printf("Via: %.2f m     Ocupação: %.2d%", (float)(comprimentoVia)/100.0, porcentagem);
        imprimirArvore(Posicoes, Posicoes->raiz);
        printf("\n");
        break;
      case 5:
        // Impressão da Fila de Espera
        exibirFila(Hash);
        break;
      case 6:
        printf("Liberando estruturas e encerrando...\n");
        break;
    }
  } while (opcao != 6);

  desalocarArvoreRBT(Vagas);
  desalocarArvoreRBT(Posicoes);
  desalocarHash(Hash);
  return 0;
}