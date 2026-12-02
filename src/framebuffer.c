#include "framebuffer.h"
#include "stb/stb_image_write.h"
#include <math.h>
#include <stdlib.h>

FrameBuffer init_frame_buffer(size_t width, size_t height) {
	FrameBuffer buf = {};

	buf.width = width;
	buf.height = height;
	buf.pixels = calloc(sizeof(vec3), width*height);
	assert(buf.pixels != NULL);

	return buf;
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
			vec3 pixel = {}; 
			glm_vec3_copy(buffer->pixels[pidx], pixel);
			data[didx+0] = (unsigned char)(fmin(1, pixel[0]) * 255.999);
			data[didx+1] = (unsigned char)(fmin(1, pixel[1]) * 255.999);
			data[didx+2] = (unsigned char)(fmin(1, pixel[2]) * 255.999);
		}
	}

	stbi_flip_vertically_on_write(1);
	int success = stbi_write_png(filename, w, h, 3, data, (sizeof(unsigned char) * line_char_count));
	return success;
}
