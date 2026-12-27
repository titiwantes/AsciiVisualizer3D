#ifndef TORUS_H
#define TORUS_H

#include "shape.h"

// R : rayon de l'anneau ; r : rayon du tube
Shape createTorus(float R, float r, int numSides, int numRings, float offsetX);

#endif
