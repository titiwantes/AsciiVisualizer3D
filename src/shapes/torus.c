#include <math.h>
#include "torus.h"

Shape createTorus(float R, float r, int numSides, int numRings, float offsetX)
{
    Shape torus = {.offsetX = offsetX};
    int index = 0;

    allocVertices(&torus, numSides * numRings);

    for (int i = 0; i < numRings; i++)
    {
        float u = (float)i / numRings * 2.0f * (float)M_PI;
        for (int j = 0; j < numSides; j++)
        {
            float v = (float)j / numSides * 2.0f * (float)M_PI;
            Point3D n = {cosf(v) * cosf(u), cosf(v) * sinf(u), sinf(v)};
            Point3D p = {R * cosf(u) + r * n.x, R * sinf(u) + r * n.y, r * n.z};
            torus.vertices[index++] = (Vertex){p, n};
        }
    }

    return torus;
}
