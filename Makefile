# Generated Makefile, Just a template. You can modify me

Var0 = clang++

.DEFAULT_GOAL := all
run:
	
src/main.cc.o: src/main.cc
	ccache ${Var0} -c src/main.cc -o build/main.cc.o  --std=gnu++23 -I include
	@echo "[[[1;32m Compiling file src/main.cc 0.0%...[0m]]"
src/parse.cc.o: src/parse.cc
	ccache ${Var0} -c src/parse.cc -o build/parse.cc.o  --std=gnu++23 -I include
	@echo "[[[1;32m Compiling file src/parse.cc 33.3%...[0m]]"
src/run.cc.o: src/run.cc
	ccache ${Var0} -c src/run.cc -o build/run.cc.o  --std=gnu++23 -I include
	@echo "[[[1;32m Compiling file src/run.cc 66.7%...[0m]]"
Link: src/main.cc.o src/parse.cc.o src/run.cc.o
	clang++ build/main.cc.o build/parse.cc.o build/run.cc.o -o build/notgnu-make
	@echo "[[[1;32m Linking 100%...[0m]]"

all:	run	src/main.cc.o	src/parse.cc.o	src/run.cc.o	Link
install:
	sudo mv build/notgnu-make /usr/bin