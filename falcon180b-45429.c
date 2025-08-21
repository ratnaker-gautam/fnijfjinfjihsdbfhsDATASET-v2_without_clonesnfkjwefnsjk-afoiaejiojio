//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define HEIGHT 20
#define WIDTH 50
#define DROPS 500

typedef struct {
    int x;
    int y;
} Point;

void init(Point *p) {
    srand(time(NULL));
    p->x = rand() % WIDTH;
    p->y = rand() % HEIGHT;
}

void draw(Point *p) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == p->y && j == p->x) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Point p;
    init(&p);
    draw(&p);

    while (1) {
        system("clear");
        draw(&p);
        printf("\n");
        for (int i = 0; i < DROPS; i++) {
            if (p.y < HEIGHT - 1) {
                p.y++;
            } else {
                printf("The rain stopped.\n");
                break;
            }
            usleep(100000);
        }
    }
    return 0;
}