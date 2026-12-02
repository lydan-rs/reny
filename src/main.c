#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "cglm/cglm.h"
#include "framebuffer.h"
#include "ray.h"


const int HEIGHT = 480;
const int WIDTH = 640;

typedef struct {
	vec3 position;
	float fov;
} Camera;

int main(int argc, char *argv[])
{
	Camera camera = {
		.position = {0.0, 0.0, 5.0}, 
		.fov = 170.0,
	};

	FrameBuffer buffer = init_frame_buffer(WIDTH, HEIGHT);
	Ray *rays = calloc(sizeof(Ray), WIDTH*HEIGHT);

	float z = 1.0/(2.0 * tan(camera.fov/2 * M_PI/180.0)); 
	printf("z value: %f\n", z);

	size_t width = buffer.width;
	size_t height = buffer.height;
	for (size_t y=0; y<height; y++) {
		for (size_t x=0; x<width; x++) {
			size_t idx = (y*width)+x;
			vec3 direction = {
				((float)x / (width-1)) - 0.5,
				(((float)y / (height-1)) -0.5) * ((float)height/width),
				-z,
			};
			glm_vec3_normalize(direction);
			glm_vec3_copy(direction, rays[idx].direction);
			glm_vec3_copy(camera.position, rays[idx].origin);
			// Ray ray = {};
			// glm_vec3_copy(direction, ray.direction);
			// glm_vec3_copy(camera.position, ray.origin);
			// rays[idx] = ray;
		}
	}

	for (size_t y=0; y<height; y++) {
		for (size_t x=0; x<width; x++) {
			size_t idx = (y*width)+x;
			// vec3 pixel = {
			// 	(float)x / (width-1),
			// 	(float)y / (height-1),
			// 	0.0
			// };
			vec3 pixel = {1,1,1};
			vec3 cam_dir = {0.0, 0.0, -1.0};
			float dot = glm_vec3_dot(cam_dir, rays[idx].direction);
			// float dot = glm_vec3_dot(cam_dir, cam_dir);
			glm_vec3_scale(pixel, dot, buffer.pixels[idx]);
			// glm_vec3_scale(pixel, dot, pixel);
			// glm_vec3_copy(pixel, buffer.pixels[idx]);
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
