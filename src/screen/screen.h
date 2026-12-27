#ifndef SCREEN_H
#define SCREEN_H

#include "../shapes/shape.h"
#include "light.h"

#define CAMERA_DISTANCE 6.0f
#define CELL_ASPECT 2.0f // un caractère est environ deux fois plus haut que large

// Portion de la scène toujours visible, quelle que soit la taille du terminal
#define VIEW_WIDTH 7.4f
#define VIEW_HEIGHT 3.6f

typedef struct
{
    int width;
    int height;
    char *buffer;
    float *depthBuffer;
    char *output; // image complète envoyée au terminal
} Screen;

// Alloue les tampons, ou les réalloue si la taille a changé.
void resizeScreen(Screen *screen, int width, int height);
void clearBuffer(Screen *screen);
void renderShape(Screen *screen, const Shape *shape, const Light *light);
void renderScreen(const Screen *screen);
void freeScreen(Screen *screen);

#endif
