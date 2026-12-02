CC = gcc
CFLAGS = -std=c11 -Wall -Wextra

ALGORITMOS = src/basicos/bubble.c src/basicos/selection.c src/basicos/insertion.c \
             src/avancados/merge.c src/avancados/quick.c src/avancados/heap.c
HEADERS = src/algoritmos.h src/metricas.h

# make -> compila o programa principal e o benchmark
all: sort_main benchmark

sort_main: src/main.c $(ALGORITMOS) $(HEADERS)
	$(CC) $(CFLAGS) src/main.c $(ALGORITMOS) -o sort_main

benchmark: src/bench.c $(ALGORITMOS) $(HEADERS)
	$(CC) $(CFLAGS) -O2 src/bench.c $(ALGORITMOS) -o benchmark

# make test -> testes automatizados
test: tests/test_basic.c $(ALGORITMOS) $(HEADERS)
	$(CC) $(CFLAGS) tests/test_basic.c $(ALGORITMOS) -o test_basic
	./test_basic

# make bench -> compila com -O2, roda as 81 combinacoes e salva docs/resultados.csv
bench: benchmark
	mkdir -p docs
	./benchmark

# make coverage -> cobertura dos seis algoritmos com gcov, salva em docs/gcov/
coverage:
	rm -rf cov
	mkdir -p cov docs/gcov
	$(CC) $(CFLAGS) --coverage -c src/basicos/bubble.c -o cov/bubble.o
	$(CC) $(CFLAGS) --coverage -c src/basicos/selection.c -o cov/selection.o
	$(CC) $(CFLAGS) --coverage -c src/basicos/insertion.c -o cov/insertion.o
	$(CC) $(CFLAGS) --coverage -c src/avancados/merge.c -o cov/merge.o
	$(CC) $(CFLAGS) --coverage -c src/avancados/quick.c -o cov/quick.o
	$(CC) $(CFLAGS) --coverage -c src/avancados/heap.c -o cov/heap.o
	$(CC) $(CFLAGS) --coverage tests/test_basic.c cov/*.o -o cov/test_cov
	./cov/test_cov > /dev/null
	gcov -o cov $(ALGORITMOS) > docs/gcov/resumo.txt
	mv *.gcov docs/gcov/
	cat docs/gcov/resumo.txt

# make profile -> profiling com gprof, salva docs/perfil_bruto.txt
# compila com -O0 (sem otimizacao) para o gprof mostrar todas as funcoes
# exemplos: make profile   |   make profile N=50000 ALG=bubble

N = 20000
ALG =
PROFILE_REPORT ?= docs/perfil_bruto.txt

ifeq ($(OS),Windows_NT)
    PROFILE_EXE = sort_main_pg.exe
    PROFILE_FLAGS = -g -pg -no-pie
else
    PROFILE_EXE = sort_main_pg
    PROFILE_FLAGS = -g -pg
endif

profile:
	mkdir -p docs
	$(CC) $(CFLAGS) -O0 $(PROFILE_FLAGS) src/main.c $(ALGORITMOS) -o $(PROFILE_EXE)
	rm -f gmon.out
	./$(PROFILE_EXE) $(N) $(ALG)
	gprof ./$(PROFILE_EXE) gmon.out > "$(PROFILE_REPORT)"
	@echo "Relatorio salvo em $(PROFILE_REPORT)"


# make cppcheck -> analise estatica, salva docs/cppcheck_bruto.txt
cppcheck:
	mkdir -p docs
	cppcheck --enable=all --std=c11 --suppress=missingIncludeSystem --suppress=checkersReport src tests > docs/cppcheck_bruto.txt 2>&1
	cat docs/cppcheck_bruto.txt

# make clean -> apaga so os arquivos gerados na compilacao (a pasta docs fica)
clean:
	rm -f sort_main benchmark test_basic sort_main_pg *.exe
	rm -f *.gcda *.gcno gmon.out
	rm -rf cov

.PHONY: all test bench coverage profile cppcheck clean
