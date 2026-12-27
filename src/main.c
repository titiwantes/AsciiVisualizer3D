#include <math.h>
#include <signal.h>
#include <time.h>
#include "screen/screen.h"
#include "screen/terminal.h"
#include "shapes/shape.h"
#include "shapes/cube.h"
#include "shapes/torus.h"

#define FPS 30
#define MAX_STEP 0.1f // évite un saut de rotation après un blocage

static volatile sig_atomic_t isRunning = 1;

static void handleStop(int sig)
{
    (void)sig;
    isRunning = 0;
}

static double now(void)
{
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

static void sleepSeconds(double seconds)
{
    if (seconds > 0)
    {
        struct timespec t = {(time_t)seconds, (long)(fmod(seconds, 1.0) * 1e9)};
        nanosleep(&t, NULL);
    }
}

int main(void)
{
    Screen screen = {0};
    Light light = createLight((Point3D){0.6f, -0.8f, -1.2f}, 1.0f);
    Shape torus = createTorus(1.1f, 0.5f, 240, 600, -1.75f);
    Shape cube = createCube(1.7f, 200, 1.75f);
    int isPaused = 0;

    signal(SIGINT, handleStop);
    signal(SIGTERM, handleStop);
    signal(SIGHUP, handleStop);
    initTerminal();

    double previous = now();

    while (isRunning)
    {
        double start = now();
        float elapsed = fminf((float)(start - previous), MAX_STEP);
        int width, height;
        char key;

        previous = start;

        while ((key = readKey()))
        {
            if (key == 'q')
                isRunning = 0;
            else if (key == ' ')
                isPaused = !isPaused;
        }

        if (!isPaused)
        {
            spinShape(&torus, elapsed);
            spinShape(&cube, elapsed);
        }

        getTerminalSize(&width, &height);
        resizeScreen(&screen, width, height);
        clearBuffer(&screen);
        renderShape(&screen, &torus, &light);
        renderShape(&screen, &cube, &light);
        renderScreen(&screen);

        sleepSeconds(1.0 / FPS - (now() - start));
    }

    freeShape(&torus);
    freeShape(&cube);
    freeScreen(&screen);
    return 0;
}
