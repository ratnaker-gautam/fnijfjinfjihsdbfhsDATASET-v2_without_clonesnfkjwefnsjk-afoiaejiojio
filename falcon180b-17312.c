//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define DROPS 500

typedef struct {
    int x, y;
} Drop;

void init(Drop drops[DROPS]) {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        drops[i].x = rand() % WIDTH;
        drops[i].y = -1;
    }
}

void draw(Drop drops[DROPS]) {
    system("clear");
    for (int i = 0; i < DROPS; i++) {
        if (drops[i].y >= 0) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void update(Drop drops[DROPS]) {
    for (int i = 0; i < DROPS; i++) {
        if (drops[i].y < HEIGHT) {
            drops[i].y++;
        } else {
            drops[i].y = -1;
            drops[i].x = rand() % WIDTH;
        }
    }
}

int main() {
    Drop drops[DROPS];
    init(drops);

    while (1) {
        draw(drops);
        usleep(100000);
        update(drops);
    }

    return 0;
}