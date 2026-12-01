reny: main.o stb_image_write.o
	echo "Compiling $@"
	clang main.o stb_image_write.o -o reny

main.o: src/main.c
	echo "Compiling $@"
	clang -c src/main.c -o main.o

stb_image_write.o: deps/stb_image_write.c deps/stb_image_write.h
	echo "Compiling $@"
	clang -c deps/stb_image_write.c -o stb_image_write.o

hello:
	echo "Hello There!"
