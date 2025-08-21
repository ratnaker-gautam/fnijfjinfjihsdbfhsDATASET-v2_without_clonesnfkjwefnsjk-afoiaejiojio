//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define DROPS 100
#define SPEED 2

typedef struct {
    int x, y;
    char c;
} drop_t;

void init_weather(drop_t drops[]) {
    int i;
    for (i = 0; i < DROPS; i++) {
        drops[i].x = rand() % WIDTH;
        drops[i].y = -1;
        drops[i].c = '.';
    }
}

void draw_drop(drop_t drop) {
    int x = drop.x;
    int y = drop.y;

    if (y >= HEIGHT) {
        drop.y = -1;
        drop.c = '.';
    } else {
        drop.y++;
        switch (drop.c) {
            case '.':
                drop.c = '-';
                break;
            case '-':
                drop.c = '*';
                break;
            case '*':
                drop.c = '+';
                break;
            case '+':
                drop.c = '~';
                break;
            case '~':
                drop.c = '~';
                break;
        }
    }

    printf("%c", drop.c);
}

void draw_weather(drop_t drops[]) {
    int i;
    for (i = 0; i < DROPS; i++) {
        draw_drop(drops[i]);
    }
}

int main() {
    srand(time(NULL));

    drop_t drops[DROPS];
    init_weather(drops);

    int i;
    for (i = 0; i < HEIGHT; i++) {
        draw_weather(drops);
        printf("\n");
    }

    return 0;
}