#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../deps/stb_image_write.h"
#include "../deps/cglm/include/cglm/cglm.h" // IWYU pragma: keep

const int HEIGHT = 480;
const int WIDTH = 640;

typedef struct {
	vec3 *pixels;
	size_t width;
	size_t height;
} FrameBuffer;

FrameBuffer init_frame_buffer(size_t width, size_t height) {
	FrameBuffer buf = {};

	buf.width = WIDTH;
	buf.height = HEIGHT;
	buf.pixels = calloc(sizeof(vec3), WIDTH*HEIGHT);
	assert(buf.pixels != NULL);

	return buf;
}

int write_frame_buffer(FrameBuffer *buffer, const char* filename) {
	assert(buffer != NULL);

	size_t line_char_count = buffer->width * 3;
	size_t char_count = buffer->height * line_char_count;
	
	unsigned char *data = calloc(sizeof(unsigned char), char_count);

	for (int y=0; y<HEIGHT; y++) {
		for (int x=0; x<WIDTH; x++) {
			int pidx = (y*WIDTH)+x;
			int didx = pidx*3;
			vec3 pixel = {}; 
			glm_vec3_copy(buffer->pixels[pidx], pixel);
			data[didx+0] = (unsigned char)(fmin(1, pixel[0]) * 255.999);
			data[didx+1] = (unsigned char)(fmin(1, pixel[1]) * 255.999);
			data[didx+2] = (unsigned char)(fmin(1, pixel[2]) * 255.999);
		}
	}

	stbi_flip_vertically_on_write(1);
	int success = stbi_write_png(filename, buffer->width, buffer->height, 
			3, data, (sizeof(unsigned char) * line_char_count));
	return success;
}

int main(int argc, char *argv[])
{

	FrameBuffer buffer = init_frame_buffer(WIDTH, HEIGHT);

	size_t width = buffer.width;
	size_t height = buffer.height;
	for (size_t y=0; y<height; y++) {
		for (size_t x=0; x<width; x++) {
			size_t idx = (y*width)+x;
			vec3 pixel = {
				(float)x / (width-1),
				(float)y / (height-1),
				0.0
			};
			glm_vec3_copy(pixel, buffer.pixels[idx]);
		}
	}

	int success = write_frame_buffer(&buffer, "img_from_buffer.png");
	if (success > 0) {
		printf("Imaged Rendered Successfully!\n");
	} else {
		printf("There was an issue rendering the image.\n");
	}

	return 0;
}
