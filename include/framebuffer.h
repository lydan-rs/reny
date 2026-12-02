// src/framebuffer.c
#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "cglm/cglm.h"

typedef struct {
	vec3 *pixels;
	size_t width;
	size_t height;
} FrameBuffer;

FrameBuffer init_frame_buffer(size_t width, size_t height);
int write_frame_buffer(FrameBuffer *buffer, const char* filename);


#endif // FRAMEBUFFER_H
