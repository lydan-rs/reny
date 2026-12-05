// src/ray.c
#ifndef RAY_H
#define RAY_H

#include "cglm/cglm.h"

typedef struct {
	vec3 origin;
	vec3 direction;
} Ray;

typedef struct {
	vec3 position;
	vec3 normal;
} HitPoint;

void ray_at(Ray ray, float t, vec3 out_point);

// bool ray_sphere_ht(vec3 o, vec3 d, vec3 c, float r);
// void ray_sphere_hp(vec3 o, vec3 d, vec3 c);
bool ray_sphere_intersect(vec3 o, vec3 d, vec3 c, float r, HitPoint *hit);

#endif // RAY_H
