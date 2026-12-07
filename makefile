all: clean tads exec _debug_tads _debug_all

clean:
	@echo "excluindo os arquivos intermediarios (código objeto)"
	rm -f ./obj/fila.o
	rm -f ./obj/insercao.o
	rm -f ./obj/menu.o
	rm -f ./obj/rb_tree.o
	rm -f ./obj/remocao.o
	rm -f ./obj/tabela_hash.o
	@echo 

	@echo "excluindo os arquivos executaveis" RED
	rm -f ./bin/app_main
	@echo

	@echo 
	@echo "excluindo os arquivos executaveis para depuracao"
	rm -f ./debug/app_main
	rm -f ./debug/app_main_completo
	@echo

tads:
	@echo "compilando os tipos abstratos de dados"
	gcc -Wall -Wextra -pedantic -c ./src/fila.c -I ./include/ -o ./obj/fila.o
	gcc -Wall -Wextra -pedantic -c ./src/insercao.c -I ./include/ -o ./obj/insercao.o
	gcc -Wall -Wextra -pedantic -c ./src/menu.c -I ./include/ -o ./obj/menu.o
	gcc -Wall -Wextra -pedantic -c ./src/rb_tree.c -I ./include/ -o ./obj/rb_tree.o
	gcc -Wall -Wextra -pedantic -c ./src/remocao.c -I ./include/ -o ./obj/remocao.o
	gcc -Wall -Wextra -pedantic -c ./src/tabela_hash.c -I ./include/ -o ./obj/tabela_hash.o
	@echo

exec:
	@echo "compilando as aplicacoes e gerando os executaveis"
	gcc -Wall -Wextra -pedantic ./apps/app_main.c ./obj/* -I ./include/ -o ./bin/app_main 
	@echo

run:
	@./bin/app_main
 
 _debug_tads:
	@echo "compilando a aplicoes e gerando o executavel com opcao de depuracao"
	gcc -Wall -Wextra -pedantic -g ./apps/app_main.c ./obj/* -I ./include/ -o ./debug/app_main
	@echo

_debug_all:
	@echo "compilando a aplicacao e gerando o executavel com opcao de depuracao completa"
	gcc -Wall -Wextra -pedantic -g ./apps/app_main.c  ./src/* -I ./include/ -o ./debug/app_main_completo
	@echo
debug_tads:
	gdb ./debug/app_main
debug_all:
	gdb ./debug/app_main_completo