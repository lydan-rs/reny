// src/ray.c
#ifndef RAY_H
#define RAY_H

#include "cglm/cglm.h"

typedef struct {
	vec3 origin;
	vec3 direction;
} Ray;

void ray_at(Ray ray, float t, vec3 out_point);

#endif // RAY_H
