//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <math.h>
#include <ncurses.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ITER 1000

typedef struct {
    int start_row;
    int end_row;
    double zoom;
    double move_x;
    double move_y;
} FractalArgs;

void* draw_fractal(void* args) {
    FractalArgs* fractal_args = (FractalArgs*)args;
    int start_row = fractal_args->start_row;
    int end_row = fractal_args->end_row;
    double zoom = fractal_args->zoom;
    double move_x = fractal_args->move_x;
    double move_y = fractal_args->move_y;

    for (int y = start_row; y < end_row; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 1.5 * (x - WIDTH / 2) / (0.5 * zoom * WIDTH) + move_x;
            double zy = (y - HEIGHT / 2) / (0.5 * zoom * HEIGHT) + move_y;
            int i;
            for (i = 0; i < MAX_ITER; i++) {
                double tmp = zx * zx - zy * zy + 0.355;
                zy = 2.0 * zx * zy + 0.355;
                zx = tmp;
                if (zx * zx + zy * zy >= 4.0) break;
            }

            int color = (int)(255 * i / MAX_ITER);
            mvaddch(y, x, (i < MAX_ITER ? ' ' : '#') + color);
        }
    }
    return NULL;
}

void initialize_ncurses() {
    initscr();
    start_color();
    for (int i = 0; i < 256; i++) {
        init_pair(i, i, 0);
    }
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
}

int main() {
    initialize_ncurses();

    FractalArgs args[2];
    pthread_t threads[2];

    for (int i = 0; i < 2; i++) {
        args[i].start_row = i * (HEIGHT / 2);
        args[i].end_row = (i + 1) * (HEIGHT / 2);
        args[i].zoom = 1;
        args[i].move_x = 0;
        args[i].move_y = 0;

        pthread_create(&threads[i], NULL, draw_fractal, (void*)&args[i]);
    }

    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }

    refresh();

    printw("Press 'q' to quit.");
    int ch;
    while ((ch = getch()) != 'q');

    endwin();
    return 0;
}