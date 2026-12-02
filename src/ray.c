#include "ray.h"

void ray_at(Ray ray, float t, vec3 out_point) {
	glm_vec3_scale(ray.direction, t, out_point);
	glm_vec3_add(ray.origin, out_point, out_point);
}
