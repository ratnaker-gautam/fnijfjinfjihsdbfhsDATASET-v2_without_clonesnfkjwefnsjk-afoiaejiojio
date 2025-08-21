//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define DROPS 500

typedef struct {
    int x;
    int y;
    char symbol;
} Drop;

void init(Drop rain[]);
void draw(Drop rain[]);
void move(Drop rain[]);
void add_drop(Drop rain[]);

int main() {
    srand(time(NULL));
    Drop rain[DROPS];
    init(rain);

    while (1) {
        system("clear");
        draw(rain);
        usleep(100000);
    }

    return 0;
}

void init(Drop rain[]) {
    int i;
    for (i = 0; i < DROPS; i++) {
        rain[i].x = rand() % WIDTH;
        rain[i].y = -10;
        rain[i].symbol = '.';
    }
}

void draw(Drop rain[]) {
    int i;
    for (i = 0; i < DROPS; i++) {
        printf("%c", rain[i].symbol);
    }
}

void move(Drop rain[]) {
    int i;
    for (i = 0; i < DROPS; i++) {
        rain[i].y++;
        if (rain[i].y >= HEIGHT) {
            rain[i].y = -10;
        }
    }
}

void add_drop(Drop rain[]) {
    int i;
    for (i = 0; i < DROPS; i++) {
        if (rain[i].y == -10) {
            rain[i].x = rand() % WIDTH;
            rain[i].y = 0;
        }
    }
}