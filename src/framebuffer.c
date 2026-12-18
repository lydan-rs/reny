#include "framebuffer.h"
#include "stb/stb_image_write.h"
#include <math.h>
#include <stdlib.h>

FrameBuffer create_frame_buffer(size_t width, size_t height) {
	FrameBuffer buf = {};

	buf.width = width;
	buf.height = height;
	buf.pixels = calloc(sizeof(vec3s), width*height);
	assert(buf.pixels != NULL);

	return buf;
}

void destroy_frame_buffer(FrameBuffer* buf) {
	free(buf->pixels);
	buf->width = 0;
	buf->height = 0;
	buf->pixels = NULL;
	buf = NULL;
}

int write_frame_buffer(FrameBuffer *buffer, const char* filename) {
	assert(buffer != NULL);

	size_t w = buffer->width;
	size_t h = buffer->height;

	size_t line_char_count = w * 3;
	size_t char_count = h * line_char_count;
	
	unsigned char *data = calloc(sizeof(unsigned char), char_count);

	for (int y=0; y<h; y++) {
		for (int x=0; x<w; x++) {
			int pidx = (y*w)+x;
			int didx = pidx*3;
			vec3s pixel = buffer->pixels[pidx]; 
			data[didx+0] = (unsigned char)(fmin(1, pixel.r) * 255.999);
			data[didx+1] = (unsigned char)(fmin(1, pixel.g) * 255.999);
			data[didx+2] = (unsigned char)(fmin(1, pixel.b) * 255.999);
		}
	}

	stbi_flip_vertically_on_write(1);
	int success = stbi_write_png(filename, w, h, 3, data, (sizeof(unsigned char) * line_char_count));
	return success;
}
