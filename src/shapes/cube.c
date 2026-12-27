#include "cube.h"

Shape createCube(float side, int steps, float offsetX)
{
    Shape cube = {.offsetX = offsetX};
    float h = side / 2.0f;
    int index = 0;

    allocVertices(&cube, 6 * steps * steps);

    for (int i = 0; i < steps; i++)
    {
        float u = -h + side * i / (steps - 1);
        for (int j = 0; j < steps; j++)
        {
            float v = -h + side * j / (steps - 1);
            for (int s = -1; s <= 1; s += 2)
            {
                cube.vertices[index++] = (Vertex){{s * h, u, v}, {s, 0, 0}};
                cube.vertices[index++] = (Vertex){{u, s * h, v}, {0, s, 0}};
                cube.vertices[index++] = (Vertex){{u, v, s * h}, {0, 0, s}};
            }
        }
    }

    return cube;
}
