# Estacionamento Feliz — Sistema de Gerenciamento de Vagas em Via Contínua

Sistema desenvolvido em linguagem C para gerenciar a alocação, remoção e fila de espera de veículos de diferentes tamanhos em uma via contínua (sem demarcação fixa de vagas), utilizando **Árvores Rubro-Negras (Red-Black Trees)** e **Tabela Hash**

## Como o Sistema Funciona

### 1. Arquitetura de Dados

O sistema mantém três estruturas principais sincronizadas em memória

* **Árvore Rubro-Negra** foi escolhida porque, na dinâmica do estacionamento, ocorrem inserções e remoções frequentes de nós — especialmente nas árvores de posições e de vagas, que são atualizadas a cada chegada ou saída de veículo. Enquanto uma árvore AVL impõe um fator de balanceamento muito rígido (exigindo mais rotações para manter a estrita diferença de altura), a Árvore Rubro-Negra oferece um balanceamento mais flexível, garantindo um número constante de rotações por operação ($O(1)$ rotações na inserção e remoção) e mantendo o tempo de busca em $O(\log n)$.

* **Árvore Rubro-Negra de Vagas (`Vagas`):** indexa todos os espaços livres disponíveis na via, ordenados primeiramente pelo **tamanho da vaga** (e pela posição inicial como critério de desempate). Permite localizar a menor vaga compatível em tempo $O(\log n)$

* **Árvore Rubro-Negra de Posições (`Posicoes`):** mapeia todos os marcos físicos ao longo da via em ordem espacial (posição inicial em centímetros). Cada nó representa o início de um carro estacionado (`tamanhoID = ID`), o início de um trecho livre (`tamanhoID = -1`) ou o limite final da via (`tamanhoID = -2`).

* **Tabela Hash (`TabelaHash`):** armazena o cadastro completo de todos os veículos ativos no sistema (estacionados com estado `E` ou aguardando na fila com estado `A`), utilizando encadeamento separado para tratamento de colisões e tamanho primo dimensionado conforme o comprimento da via.

### 2. Fluxo de Operações

1. **Inicialização da Via:** o usuário informa o comprimento total da rua em metros (convertido internamente para centímetros inteiros para evitar imprecisão de ponto flutuante). O sistema cria uma única vaga livre cobrindo toda a extensão e insere os marcadores de início (`0`) e fim (`comprimentoVia`).

2. **Chegada de Veículo:**
   * O sistema valida se o ID é único e se o veículo cabe no comprimento total da via.
   * Consulta a árvore `Vagas` pela menor lacuna maior ou igual ao tamanho do carro.
   * Se houver vaga, o carro ocupa o início daquele trecho, a vaga original é removida de `Vagas` e a sobra (se houver) é reinserida como uma nova vaga menor.
   * Se não houver espaço contínuo, o veículo permanece registrado na Tabela Hash com status de espera (`A`).

3. **Saída de Veículo:**
   * Localiza o veículo na Tabela Hash e seus limites físicos (`x` e `y`) na árvore `Posicoes`.
   * Utiliza percurso em-ordem (`verificaAntes` e `verificaDepois`) na árvore `Posicoes` para verificar se os trechos imediatamente vizinhos estão livres.
   * Caso existam vagas adjacentes à esquerda e/ou à direita, elas são removidas de `Vagas` e fundidas em uma única vaga contínua maior.
   * O registro do veículo é removido da Tabela Hash e o sistema verifica se algum veículo da fila de espera pode ocupar a nova vaga liberada.

4. **Consultas e Visualização:**
   * **Consulta por ID:** informa se o veículo está estacionado (com intervalo exato em metros) ou na fila de espera.
   * **Mapa da Via:** exibe o comprimento total, o percentual de ocupação e imprime todos os segmentos livres e ocupados em ordem espacial.
   * **Fila de Espera:** lista os veículos aguardando vaga e permite tentar alocá-los.

---

## Estrutura de Diretórios

```text
.
├── apps/
│   └── app_main.c       # Ponto de entrada e loop principal do menu
├── include/
│   ├── fila.h           # Protótipos da fila de espera e exibição do mapa
│   ├── insercao.h       # Protótipos da lógica de chegada e alocação Best-Fit
│   ├── menu.h           # Protótipos de interface e validação de entrada
│   ├── rbtree.h         # Definições e operações da Árvore Rubro-Negra
│   ├── remocao.h        # Protótipos de saída e fusão de vagas adjacentes
│   └── tabela_hash.h    # Definições e operações da Tabela Hash
├── src/
│   ├── fila.c
│   ├── insercao.c
│   ├── menu.c
│   ├── rb_tree.c
│   ├── remocao.c
│   └── tabela_hash.c
├── obj/                 # Arquivos objeto intermediários (.o)
├── bin/                 # Executável principal gerado
├── debug/               # Executáveis compilados com símbolos de depuração (-g)
└── makefile             # Automação de build e limpeza
```

---

## Pré-requisitos por Sistema Operacional

Para compilar e executar o projeto, seu computador precisa de um compilador C compatível com o padrão C99/C11 (`gcc`) e da ferramenta `make`.

### Linux (Ubuntu / Debian e derivados)
Instale o pacote essencial de compilação pelo terminal:
```bash
sudo apt update
sudo apt install build-essential gdb
```
*(Em distribuições baseadas em Fedora/RHEL, utilize `sudo dnf install gcc make gdb`; no Arch Linux, `sudo pacman -S base-devel gdb`).*

### Windows
Você precisa instalar o ambiente **MinGW-w64** (ou MSYS2) contendo `gcc` e `mingw32-make`:
1. Instale o [MSYS2](https://www.msys2.org/) ou o **MinGW-w64**.
2. No terminal do MSYS2, instale o toolchain:
   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc make mingw-w64-ucrt-x86_64-gdb
   ```
3. Adicione a pasta `bin` do compilador (ex: `C:\msys64\ucrt64\bin` ou `C:\MinGW\bin`) à variável de ambiente **PATH** do Windows.
4. *(Opcional)* Caso o seu sistema utilize `mingw32-make` em vez de `make`, basta executar `mingw32-make` nos comandos abaixo.

### macOS
Instale as ferramentas de linha de comando da Apple (*Xcode Command Line Tools*):
```bash
xcode-select --install
```

---

## Como Compilar e Executar

Certifique-se de que as pastas `obj`, `bin` e `debug` existam na raiz do projeto (caso ainda não existam, crie-as com `mkdir -p obj bin debug`).

### 1. Compilar todo o projeto
Na raiz do repositório, execute:
```bash
make
```
Esse comando limpa builds anteriores, compila os módulos em `./src/` com as flags estritas `-Wall -Wextra -pedantic`, gera o executável principal em `./bin/app_main` e cria as versões de depuração em `./debug/`.

### 2. Executar o programa
* **Via Makefile:**
  ```bash
  make run
  ```
* **Diretamente pelo terminal:**
  * Linux / macOS: `./bin/app_main`
  * Windows (CMD/PowerShell): `.\bin\app_main.exe`

### 3. Comandos Auxiliares do Makefile
* `make clean`: remove arquivos objeto (`.o`) e executáveis gerados.
* `make tads`: compila apenas os Tipos Abstratos de Dados para `./obj/`.
* `make exec`: gera apenas o executável principal em `./bin/app_main`.
* `make debug_tads` ou `make debug_all`: inicia o depurador `gdb` carregando os binários com símbolos de depuração.