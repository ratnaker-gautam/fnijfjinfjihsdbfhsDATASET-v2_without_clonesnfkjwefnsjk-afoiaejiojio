//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define FPS 60
#define GRAVITY 0.98
#define WIND_MINUS 0.5
#define WIND_PLUS 0.5
#define RADIUS 1.0

typedef struct {
    int x, y;
    double vx, vy;
} object;

void draw_square(int x, int y, int color) {
    for (int i = 0; i < 5; i++) {
        printf("%c", i % 2 == 0 ? ' ' : '*');
        if (i == 0) printf("\n");
        if (y + i < HEIGHT && x + i >= 0 && x + i < WIDTH)
            putchar(color);
    }
}

void update(object *obj) {
    obj->vy += GRAVITY;
    obj->x += obj->vx;

    if (obj->y + RADIUS >= HEIGHT) {
        obj->y = HEIGHT - RADIUS;
        obj->vy = -fabs(obj->vy) * 0.5;
    }

    obj->x += obj->vx;

    if (obj->x < 0 || obj->x > WIDTH - 2)
        obj->vx = -obj->vx + rand() % 2 == 0 ? WIND_MINUS : WIND_PLUS;
}

int main() {
    srand(time(NULL));
    object obj = { WIDTH / 2, 0, 0, 0 };

    while (1) {
        system("clear");

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == obj.x && y == obj.y)
                    draw_square(x, y, 218);
                else
                    draw_square(x, y, 179);
            }
        }

        update(&obj);

        printf("\033[H\033[2J");
        fflush(stdout);
        usleep(1000000 / FPS);
    }

    return 0;
}