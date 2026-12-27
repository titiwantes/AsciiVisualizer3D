#ifndef CUBE_H
#define CUBE_H

#include "shape.h"

// side : longueur d'une arête ; steps : nombre de points par arête (>= 2)
Shape createCube(float side, int steps, float offsetX);

#endif
