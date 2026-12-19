#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "cglm/struct.h"
#include "framebuffer.h"
#include "ray.h"


const int HEIGHT = 480;
const int WIDTH = 640;

typedef struct {
	vec3s position;
	float fov;
} Camera;

int main(int argc, char *argv[])
{
	Camera camera = {
		.position = {0.0, 0.0, 5.0},
		.fov = 90.0,
	};

	FrameBuffer frame_buffer = create_frame_buffer(WIDTH, HEIGHT);
	RayBuffer ray_buffer = create_ray_buffer(WIDTH*HEIGHT);

	float z = 1.0/(2.0 * tan(camera.fov/2 * M_PI/180.0)); 
	printf("z value: %f\n", z);

	size_t width = frame_buffer.width;
	size_t height = frame_buffer.height;
	for (size_t y=0; y<height; y++) {
		for (size_t x=0; x<width; x++) {
			size_t idx = (y*width)+x;
			vec3s direction = {
				((float)x / (width-1)) - 0.5,
				(((float)y / (height-1)) -0.5) * ((float)height/width),
				-z,
			};
			direction = glms_vec3_normalize(direction);
			ray_buffer.direction[idx] = direction;
			ray_buffer.origin[idx] = camera.position;	
		}
	}

	float radius = 1.0;
	vec3s c = GLM_VEC3_ZERO_INIT;

	for (size_t y=0; y<height; y++) {
		for (size_t x=0; x<width; x++) {
			size_t idx = (y*width)+x;
			vec3s pixel = {0.25,0.25,0.25};
			vec3s o = ray_buffer.origin[idx];
			vec3s d = ray_buffer.direction[idx];
			HitPoint hit = {};
			bool hit_sphere = ray_sphere_intersect(o,	d, c, radius, &hit);
			if (hit_sphere) {
				pixel = hit.normal;
				pixel = glms_vec3_adds(pixel, 1.0f);
				pixel = glms_vec3_scale(pixel, 0.5f);
				pixel = glms_vec3_clamp(pixel, 0.0, 1.0);
			}
			frame_buffer.pixels[idx] = pixel;
		}
	}

	// TODO: Explore color space transforms.
	int success = write_frame_buffer(&frame_buffer, "sphere_normal.png");
	if (success > 0) {
		printf("Imaged Rendered Successfully!\n");
	} else {
		printf("There was an issue rendering the image.\n");
	}

	destroy_frame_buffer(&frame_buffer);
	destroy_ray_buffer(&ray_buffer);

	return 0;
}
