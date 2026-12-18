// src/ray.c
#ifndef RAY_H
#define RAY_H

#include "cglm/struct.h"

typedef struct {
	vec3s* origin;
	vec3s* direction;
	size_t count;
} RayBuffer;

typedef struct {
	vec3s position;
	vec3s normal;
} HitPoint;

RayBuffer create_ray_buffer(size_t count);
void destroy_ray_buffer(RayBuffer* buf);

vec3s ray_at(vec3s origin, vec3s direction, float t);

bool ray_sphere_intersect(vec3s o, vec3s d, vec3s c, float r, HitPoint *hit);

#endif // RAY_H
