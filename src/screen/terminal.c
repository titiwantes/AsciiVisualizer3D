#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#include "terminal.h"

#define DEFAULT_WIDTH 80
#define DEFAULT_HEIGHT 24

static struct termios savedTermios;
static int termiosSaved = 0;

static void restoreTerminal(void)
{
    printf("\x1b[?25h\x1b[?1049l");
    fflush(stdout);
    if (termiosSaved)
        tcsetattr(STDIN_FILENO, TCSANOW, &savedTermios);
}

void initTerminal(void)
{
    if (tcgetattr(STDIN_FILENO, &savedTermios) == 0)
    {
        struct termios raw = savedTermios;

        termiosSaved = 1;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = 0; // lecture non bloquante
        raw.c_cc[VTIME] = 0;
        raw.c_cc[VSUSP] = _POSIX_VDISABLE; // Ctrl+Z laisserait le terminal en plein écran
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    atexit(restoreTerminal);
    printf("\x1b[?1049h\x1b[?25l");
}

void getTerminalSize(int *width, int *height)
{
    struct winsize size;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_col > 0 && size.ws_row > 0)
    {
        *width = size.ws_col;
        *height = size.ws_row;
    }
    else
    {
        *width = DEFAULT_WIDTH;
        *height = DEFAULT_HEIGHT;
    }
}

char readKey(void)
{
    char key;

    if (termiosSaved && read(STDIN_FILENO, &key, 1) == 1)
        return key;
    return 0;
}
