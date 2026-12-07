#include <stdio.h>
#include <stdlib.h>
#include "insercao.h"
#include "rbtree.h"
#include "remocao.h"
#include "tabela_hash.h"
#include "fila.h"
#include "menu.h"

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
        NoH *carro;
        do{
          lerDadosChegada(&id, &tamanho);
          carro = inserirHash(Hash, id, tamanho);
          if(carro == NULL) printf("\nO id que voce inseriu ja pertence a um carro! Insira um id valido\n");
          if(tamanho > comprimentoVia) printf("\nO tamanho voce inseriu eh maior que a via! (%.2fm)\n", ((float)comprimentoVia)/100.0);
        }while(carro == NULL || tamanho > comprimentoVia);
        inserirCarro(carro, Vagas, Posicoes);
        break;
      }
      case 2: {
        int id = lerIdVeiculo();
        NoH *carro = buscarHash(Hash, id);
        removerCarro(carro, Posicoes, Vagas);
        if(carro != NULL){
          removerHash(Hash, carro->id);
          inserirFila(Hash, Vagas, Posicoes);
        }
        break;
      }
      case 3: {
        int id = lerIdVeiculo();
        NoH *c = buscarHash(Hash, id);
        if (c == NULL) printf("\nVeiculo %d nao encontrado.\n", id);
        else if (c->estado == E){
          printf("\n[%d %.2fm] esta ESTACIONADO em [%.2fm ate %.2fm]\n", c->id, ((float)c->tamanho)/100.0, ((float)c->inicio)/100.0, ((float)(c->inicio + c->tamanho))/100.0);
        }
        else printf("\n[%d  %.2f] esta na fila de espera.\n", c->id, ((float)c->tamanho)/100.0);
        break;
      }
      case 4: {
        int ocupado = tamanhoTotal(Hash);
        int porcentagem;
        if(comprimentoVia > 0){
          porcentagem = (ocupado * 100) / comprimentoVia;
        }else porcentagem = 0;
        printf("\n\nVia: %.2f m     Ocupacao: %.2d%%\n", (float)(comprimentoVia)/100.0, porcentagem);
        imprimirArvore(Posicoes, Posicoes->raiz);
        printf("\n");
        break;
      }
      case 5: {
        // Impressão da Fila de Espera
        exibirFila(Hash);
        inserirFila(Hash, Vagas, Posicoes);
        break;
      }
      case 6: {
        printf("Liberando estruturas e encerrando...\n");
        break;
      }
    }
  } while (opcao != 6);

  desalocarArvoreRBT(Vagas);
  desalocarArvoreRBT(Posicoes);
  desalocarHash(Hash);
  return 0;
}