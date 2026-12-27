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
    Point3D normal; // normale unitaire de la surface en ce point
} Vertex;

typedef struct
{
    Vertex *vertices; // centrés sur l'origine
    int size;
    float A; // angles de rotation, en radians
    float B;
    float C;
    float offsetX; // position horizontale dans la scène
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
