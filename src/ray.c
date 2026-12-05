#include "ray.h"

void ray_at(Ray ray, float t, vec3 out_point) {
	glm_vec3_scale(ray.direction, t, out_point);
	glm_vec3_add(ray.origin, out_point, out_point);
}

// Uses geometric technique from Realtime-Rendering Fourth Edition.
bool ray_sphere_intersect(vec3 o, vec4 d, vec3 c, float r, HitPoint *hit) {
	vec3 l = {};
	glm_vec3_sub(c, o, l);
	const float s = glm_vec3_dot(l, d);
	const float l2 = glm_vec3_dot(l, l);
	const float r2 = r*r;
	if (s<0 && l2>r2) { return false; }

	const float m2 = l2-(s*s);
	if (m2 > r2) { return false; }

	if (hit != NULL) {
		const float q = sqrtf(r2-m2);
		float t = 0;
		if (l2>r2) {
			t = s-q;
		} else {
			t = s+q;
		}

		vec3 p = {};
		glm_vec3_scale(d, t, p);
		glm_vec3_add(p, o, p);
		vec3 n = {};
		glm_vec3_normalize_to(p, n);
		
		glm_vec3_copy(p, hit->position);
		glm_vec3_copy(n, hit->normal);
	}

	return true;
}
