//LLAMA2-13B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    int x;
    int y;
    int size;
    char color;
} DOT;

typedef struct {
    DOT dots[100];
    int numDots;
} DOT_ARRAY;

void initDotArray(DOT_ARRAY *array) {
    int i;
    for (i = 0; i < 100; i++) {
        array->dots[i].x = rand() % WINDOW_WIDTH;
        array->dots[i].y = rand() % WINDOW_HEIGHT;
        array->dots[i].size = rand() % 10 + 1;
        array->dots[i].color = (rand() % 2) ? 1 : 0;
    }
    array->numDots = i;
}

void drawDotArray(DOT_ARRAY *array) {
    int i;
    for (i = 0; i < array->numDots; i++) {
        if (array->dots[i].color == 1) {
            printf("(\\033[30;40m%d, %d)", array->dots[i].x, array->dots[i].y);
        } else {
            printf("(\\033[31;40m%d, %d)", array->dots[i].x, array->dots[i].y);
        }
    }
}

void moveDots(DOT_ARRAY *array) {
    int i;
    for (i = 0; i < array->numDots; i++) {
        array->dots[i].x += rand() % 3 - 1;
        array->dots[i].y += rand() % 3 - 1;
    }
}

int main() {
    DOT_ARRAY array;
    initDotArray(&array);

    while (1) {
        moveDots(&array);
        drawDotArray(&array);
        printf("\n");
        sleep(1);
    }

    return 0;
}