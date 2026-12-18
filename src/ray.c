#include "ray.h"

RayBuffer create_ray_buffer(size_t count) {
	RayBuffer rays= {};
	rays.count = count;
	rays.origin = calloc(sizeof(vec3s), count);
	rays.direction = calloc(sizeof(vec3s), count);
	return rays;
}


void destroy_ray_buffer(RayBuffer* buf) {
	free(buf->origin);
	buf->origin = NULL;
	free(buf->direction);
	buf->direction = NULL;
	buf->count = 0;
	buf = NULL;
}

vec3s ray_at(vec3s origin, vec3s direction, float t){
	vec3s out_point = {0,0,0};
	out_point = glms_vec3_scale(direction, t);
	out_point = glms_vec3_add(origin, out_point);
	return out_point;
}

// Uses geometric technique from Realtime-Rendering Fourth Edition.
bool ray_sphere_intersect(vec3s o, vec3s d, vec3s c, float r, HitPoint *hit) {
	vec3s l = {0,0,0};
	l = glms_vec3_sub(c, o);
	const float s = glms_vec3_dot(l, d);
	const float l2 = glms_vec3_dot(l, l);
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

		vec3s p = {};
		p = glms_vec3_scale(d, t);
		p = glms_vec3_add(p, o);
		vec3s n = glms_vec3_normalize(p);
		
		hit->position = p;
		hit->normal = n;
	}

	return true;
}
