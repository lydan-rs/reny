OBJECTS = main.o framebuffer.o ray.o stb_image_write.o

# Why do I need -lm??
reny: $(OBJECTS)
	echo "Compiling $@"
	clang $(OBJECTS) -o reny -lm

main.o: src/main.c include/framebuffer.h include/ray.h
	echo "Compiling $@"
	# clang -I include -c src/main.c -o main.o
	clang -I include -c $< -o $@

framebuffer.o: src/framebuffer.c include/framebuffer.h
	echo "Compiling $@"
	clang -I include -c $< -o $@

ray.o: src/ray.c include/ray.h
	echo "Compiling $@"
	clang -I include -c $< -o $@
	
stb_image_write.o: deps/stb_image_write.c deps/stb_image_write.h
	echo "Compiling $@"
	clang -c deps/stb_image_write.c -o stb_image_write.o


# As clean has no prereqs, it always runs unless a file called clean exists.
# By marking clean as a prereq of .PHONY, clean will run every time we call it,
# even if a file of the same name exists.
.PHONY: clean 
clean:
	rm $(OBJECTS) reny


.PHONY: run
run:
	./reny

