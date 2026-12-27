#ifndef SCREEN_H
#define SCREEN_H

#include "../shapes/shape.h"
#include "light.h"

#define CAMERA_DISTANCE 6.0f
#define CELL_ASPECT 2.0f

#define VIEW_WIDTH 7.4f
#define VIEW_HEIGHT 3.6f

typedef struct
{
    int width;
    int height;
    char *buffer;
    float *depthBuffer;
    char *output;
} Screen;

void resizeScreen(Screen *screen, int width, int height);
void clearBuffer(Screen *screen);
void renderShape(Screen *screen, const Shape *shape, const Light *light);
void renderScreen(const Screen *screen);
void freeScreen(Screen *screen);

#endif
