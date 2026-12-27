#ifndef SHAPE_H
#define SHAPE_H

typedef struct
{
    float x;
    float y;
    float z;
} Point3D;

typedef struct
{
    Point3D position;
    Point3D normal;
} Vertex;

typedef struct
{
    Vertex *vertices;
    int size;
    float A;
    float B;
    float C;
    float offsetX;
} Shape;

typedef struct
{
    float m[3][3];
} Rotation;

Rotation shapeRotation(const Shape *shape);
Point3D rotate(const Rotation *r, Point3D p);
void spinShape(Shape *shape, float seconds);
void allocVertices(Shape *shape, int size);
void freeShape(Shape *shape);

#endif
