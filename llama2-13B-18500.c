//LLAMA2-13B DATASET v1.0 Category: Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MAX_NUMBER_OF_STARS 100

typedef struct star {
    int x;
    int y;
    int size;
    int speed;
} star;

star stars[MAX_NUMBER_OF_STARS];

void draw_stars() {
    for (int i = 0; i < MAX_NUMBER_OF_STARS; i++) {
        printf("*%c", stars[i].size == 0 ? ' ' : stars[i].size == 1 ? '*' : '#');
    }
}

void move_stars() {
    for (int i = 0; i < MAX_NUMBER_OF_STARS; i++) {
        stars[i].x += stars[i].speed;
        if (stars[i].x >= 80) {
            stars[i].x = 0;
        }
    }
}

void generate_stars() {
    for (int i = 0; i < MAX_NUMBER_OF_STARS; i++) {
        stars[i].x = rand() % 80;
        stars[i].y = rand() % 20;
        stars[i].size = rand() % 3;
        stars[i].speed = rand() % 2 - 1;
    }
}

int main() {
    srand(time(NULL));
    generate_stars();
    draw_stars();
    move_stars();
    draw_stars();
    return 0;
}