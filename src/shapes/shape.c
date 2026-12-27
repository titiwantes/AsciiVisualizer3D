#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "shape.h"

// Vitesses de rotation, en radians par seconde
#define SPEED_A 1.0f
#define SPEED_B 0.6f
#define SPEED_C 0.4f

void allocVertices(Shape *shape, int size)
{
    shape->size = size;
    shape->vertices = malloc(size * sizeof(Vertex));
    if (!shape->vertices)
    {
        perror("Failed to allocate memory for shape vertices");
        exit(EXIT_FAILURE);
    }
}

void freeShape(Shape *shape)
{
    free(shape->vertices);
    shape->vertices = NULL;
    shape->size = 0;
}

// La matrice est calculée une fois par image plutôt qu'à chaque point.
Rotation shapeRotation(const Shape *s)
{
    float sinA = sinf(s->A), cosA = cosf(s->A);
    float sinB = sinf(s->B), cosB = cosf(s->B);
    float sinC = sinf(s->C), cosC = cosf(s->C);

    return (Rotation){{
        {cosB * cosC, sinA * sinB * cosC + cosA * sinC, sinA * sinC - cosA * sinB * cosC},
        {-cosB * sinC, cosA * cosC - sinA * sinB * sinC, sinA * cosC + cosA * sinB * sinC},
        {sinB, -sinA * cosB, cosA * cosB},
    }};
}

Point3D rotate(const Rotation *r, Point3D p)
{
    return (Point3D){
        r->m[0][0] * p.x + r->m[0][1] * p.y + r->m[0][2] * p.z,
        r->m[1][0] * p.x + r->m[1][1] * p.y + r->m[1][2] * p.z,
        r->m[2][0] * p.x + r->m[2][1] * p.y + r->m[2][2] * p.z,
    };
}

void spinShape(Shape *shape, float seconds)
{
    const float turn = 2.0f * (float)M_PI;

    shape->A = fmodf(shape->A + SPEED_A * seconds, turn);
    shape->B = fmodf(shape->B + SPEED_B * seconds, turn);
    shape->C = fmodf(shape->C + SPEED_C * seconds, turn);
}
