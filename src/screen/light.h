#ifndef LIGHT_H
#define LIGHT_H

#include "../shapes/shape.h"

#define AMBIENT_LIGHT 0.12f
#define DIFFUSE_LIGHT 0.70f
#define SPECULAR_LIGHT 0.30f
#define SPECULAR_EXPONENT 20.0f

typedef struct
{
    Point3D direction; // unitaire, de la surface vers la lumière
    float intensity;
} Light;

Light createLight(Point3D direction, float intensity);

// Luminosité (0 à 1) d'un point ; normal et view sont unitaires.
float computeLight(const Light *light, Point3D normal, Point3D view);

#endif
