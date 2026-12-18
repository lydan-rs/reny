// src/framebuffer.c
#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "cglm/struct.h"

typedef struct {
	vec3s *pixels;
	size_t width;
	size_t height;
} FrameBuffer;

FrameBuffer create_frame_buffer(size_t width, size_t height);
void destroy_frame_buffer(FrameBuffer* buf);
int write_frame_buffer(FrameBuffer *buffer, const char* filename);


#endif // FRAMEBUFFER_H
