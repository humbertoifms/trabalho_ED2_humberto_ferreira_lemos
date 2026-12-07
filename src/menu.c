#include <stdio.h>
#include <stdlib.h>
#include "menu.h"

int captarMetros(){
  double temp;
  if (scanf(" %lf", &temp) != 1) {
    while (getchar() != '\n');
    temp = -1.0f;
  }
  return (int)(temp * 100.0 + 0.5);
}

int verificaOpcoes(int cmc, int fim, int resposta) {
  if (resposta > fim || resposta < cmc){
    printf("Opção errada, tente novamente!\n");
    return 0;
  }
  return 1;
}

int inicio() {
  int r;
  do {          
    printf("\n\t========== Bem vindo ao ESTACIONAMENTO FELIZ! ==========\n");
    printf("-O que voce deseja fazer hoje?\n");
    printf("\t1-Criar Estacionamento\n");
    printf("\t2-Sair\n");
    printf("Digite um inteiro: ");
    if (scanf(" %d", &r) != 1) {
      while (getchar() != '\n'); // Limpa o buffer caso digitem letra
      r = -1;
    }
  } while (verificaOpcoes(1, 2, r) == 0);
  return r;
}

int menu() {
  int r;
  do {
    printf("\n\t========== ESTACIONAMENTO FELIZ ==========\n");
    printf("-O que voce deseja fazer agora?\n");
    printf("\t1-Registrar chegada de veiculo\n");
    printf("\t2-Registrar saida de veiculo\n");
    printf("\t3-Consultar situacao de veiculo (ID)\n");
    printf("\t4-Imprimir mapa da via\n");
    printf("\t5-Exibir fila de espera\n");
    printf("\t6-Encerrar e liberar memoria\n");
    printf("Digite um inteiro: ");
    if (scanf(" %d", &r) != 1) {
      while (getchar() != '\n');
      r = -1;
    }
  } while (verificaOpcoes(1, 6, r) == 0);
  return r;
}

int lerTamanhoVia() {
  int tam;
  do {
    printf("\n-Informe o comprimento total da via em metros: ");
    tam = captarMetros();
  } while (tam <= 0);
  return tam;
}

int lerIdVeiculo() {
  int id;
  do {
    printf("-Digite o ID do veiculo (ID > 0): ");
    if (scanf(" %d", &id) != 1) {
      while (getchar() != '\n');
      id = -1;
    }
  } while (id < 0);
  return id;
}

void lerDadosChegada(int *id, int *tamanho) {
  *id = lerIdVeiculo();
  do {
    printf("-Digite o tamanho do veiculo em metros: ");
    *tamanho = captarMetros();
  } while (*tamanho <= 0);
}