#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "screen.h"

// Du plus sombre au plus lumineux
static const char RAMP[] = ".:-=+*#%@";

#define CURSOR_HOME "\x1b[H"

void resizeScreen(Screen *screen, int width, int height)
{
    if (screen->buffer && screen->width == width && screen->height == height)
        return;

    size_t cells = (size_t)width * height;

    freeScreen(screen);
    screen->width = width;
    screen->height = height;
    screen->buffer = malloc(cells);
    screen->depthBuffer = malloc(cells * sizeof(float));
    screen->output = malloc(strlen(CURSOR_HOME) + cells + 2 * (size_t)height);

    if (!screen->buffer || !screen->depthBuffer || !screen->output)
    {
        perror("Failed to allocate memory for screen buffers");
        exit(EXIT_FAILURE);
    }
}

void freeScreen(Screen *screen)
{
    free(screen->buffer);
    free(screen->depthBuffer);
    free(screen->output);
    *screen = (Screen){0};
}

void clearBuffer(Screen *screen)
{
    size_t cells = (size_t)screen->width * screen->height;

    memset(screen->buffer, ' ', cells);
    memset(screen->depthBuffer, 0, cells * sizeof(float));
}

void renderShape(Screen *screen, const Shape *shape, const Light *light)
{
    Rotation rotation = shapeRotation(shape);
    float scaleY = fminf(screen->height / VIEW_HEIGHT, screen->width / (VIEW_WIDTH * CELL_ASPECT));
    float scaleX = scaleY * CELL_ASPECT;

    for (int i = 0; i < shape->size; i++)
    {
        Point3D p = rotate(&rotation, shape->vertices[i].position);
        Point3D n = rotate(&rotation, shape->vertices[i].normal);
        p.x += shape->offsetX;

        // Du point vers la caméra, placée en (0, 0, -CAMERA_DISTANCE)
        Point3D view = {-p.x, -p.y, -CAMERA_DISTANCE - p.z};
        float facing = n.x * view.x + n.y * view.y + n.z * view.z;
        if (facing <= 0 || view.z >= 0)
            continue; // face arrière, ou point derrière la caméra

        float depth = CAMERA_DISTANCE / -view.z; // plus grand = plus proche
        int x = (int)floorf(screen->width / 2.0f + scaleX * depth * p.x);
        int y = (int)floorf(screen->height / 2.0f + scaleY * depth * p.y);
        if (x < 0 || x >= screen->width || y < 0 || y >= screen->height)
            continue;

        int index = x + y * screen->width;
        if (depth <= screen->depthBuffer[index])
            continue;
        screen->depthBuffer[index] = depth;

        float length = sqrtf(view.x * view.x + view.y * view.y + view.z * view.z);
        view = (Point3D){view.x / length, view.y / length, view.z / length};

        int last = (int)sizeof(RAMP) - 2;
        screen->buffer[index] = RAMP[(int)lroundf(computeLight(light, n, view) * last)];
    }
}

void renderScreen(const Screen *screen)
{
    char *ptr = screen->output;

    memcpy(ptr, CURSOR_HOME, strlen(CURSOR_HOME));
    ptr += strlen(CURSOR_HOME);

    for (int i = 0; i < screen->height; i++)
    {
        if (i > 0) // pas de saut après la dernière ligne : l'écran défilerait
        {
            *ptr++ = '\r';
            *ptr++ = '\n';
        }
        memcpy(ptr, screen->buffer + (size_t)i * screen->width, screen->width);
        ptr += screen->width;
    }

    fwrite(screen->output, 1, ptr - screen->output, stdout);
    fflush(stdout);
}
