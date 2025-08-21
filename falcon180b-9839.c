//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define DROPS 500

enum {
    CLEAR = 0,
    CLOUDY = 1,
    RAINY = 2
};

typedef struct {
    int x;
    int y;
    int type;
} Drop;

void init(Drop drops[]) {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        drops[i].x = rand() % WIDTH;
        drops[i].y = rand() % HEIGHT;
        drops[i].type = rand() % 3;
    }
}

void draw(Drop drops[]) {
    for (int i = 0; i < DROPS; i++) {
        if (drops[i].type == CLEAR) {
            printf(".");
        } else if (drops[i].type == CLOUDY) {
            printf("o");
        } else {
            printf("*");
        }
    }
}

void update(Drop drops[]) {
    for (int i = 0; i < DROPS; i++) {
        drops[i].y++;
        if (drops[i].y >= HEIGHT) {
            drops[i].y = 0;
        }
    }
}

int main() {
    Drop drops[DROPS];
    init(drops);

    while (1) {
        system("clear");
        draw(drops);
        update(drops);
        usleep(50000);
    }

    return 0;
}