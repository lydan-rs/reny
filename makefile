reny: main.o
	echo "Compiling $@"
	clang main.o -o reny

main.o: src/main.c
	echo "Compiling $@"
	clang -c src/main.c -o main.o
