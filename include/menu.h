#ifndef MENU_H
#define MENU_H

// funcao modular responsavel por validar a entrada das opcoes de escolha do usuario
int verificaOpcoes(int cmc, int fim, int resposta);
// tela inicial do estacionamento
int inicio();
// menu principal do estacionamento
int menu();
// responsavel por ler o tamanho da via desejada pelo usuario
int lerTamanhoVia();
// responsavel por ler dados do veiculo a ser inserido pelo usuario
void lerDadosChegada(int *id, int *tamanho);
// responsavel por ler o id inserido pelo usuario e valida-lo
int lerIdVeiculo();

#endif