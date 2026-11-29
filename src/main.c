#include <stdio.h>
#include <stdlib.h>
#include "../deps/stb_image_write.h"

const int HEIGHT = 480;
const int WIDTH = 640;

int main(int argc, char *argv[])
{
	printf("Hello There!\n");

	unsigned char *data = malloc(sizeof(unsigned char) * (HEIGHT*WIDTH*3));
	
	for (int y=0; y<HEIGHT; y++) {
		for (int x=0; x<WIDTH; x++) {
			int idx = ((y*WIDTH)+x)*3;
			data[idx]   = (unsigned char)( (float)x/(WIDTH-1) * 255 );
			data[idx+1] = (unsigned char)( (float)y/(HEIGHT-1) * 255 );
			data[idx+2] = 0;
		}
	}

	stbi_flip_vertically_on_write(1);
	int success = stbi_write_png("hello_image.png", WIDTH, HEIGHT, 3, data, (sizeof(unsigned char) * (WIDTH*3)));
	if (success > 0) {
		printf("Imaged Rendered Successfully!\n");
	} else {
		printf("There was an issue rendering the image.\n");
	}

	return 0;
}
