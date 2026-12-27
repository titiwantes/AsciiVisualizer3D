#ifndef LIGHT_H
#define LIGHT_H

#include "../shapes/shape.h"

#define AMBIENT_LIGHT 0.12f
#define DIFFUSE_LIGHT 0.70f
#define SPECULAR_LIGHT 0.30f
#define SPECULAR_EXPONENT 20.0f

typedef struct
{
    Point3D direction;
    float intensity;
} Light;

Light createLight(Point3D direction, float intensity);

float computeLight(const Light *light, Point3D normal, Point3D view);

#endif
