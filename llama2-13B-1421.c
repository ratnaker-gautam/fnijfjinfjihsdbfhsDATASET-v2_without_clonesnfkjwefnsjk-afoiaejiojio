//LLAMA2-13B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SHAPE_COUNT 5
#define SHAPE_SIZE 10

typedef struct {
    int x, y, w, h;
} shape_t;

shape_t shapes[SHAPE_COUNT] = {
    {0, 0, 10, 10}, // Square
    {0, 10, 10, 10}, // Rectangle
    {10, 0, 10, 10}, // Triangle
    {10, 10, 10, 10}, // Circle
    {0, 0, 5, 5}    // Star
};

void shape_shift(shape_t *shapes, int count) {
    int i, j, k;
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            for (k = 0; k < count; k++) {
                if (i != j && j != k && k != i) {
                    shapes[i].x = shapes[j].x + (k - i) * (shapes[j].w - shapes[i].w) / (count - 1);
                    shapes[i].y = shapes[j].y + (k - i) * (shapes[j].h - shapes[i].h) / (count - 1);
                    break;
                }
            }
        }
    }
}

int main() {
    int i, j;
    for (i = 0; i < SHAPE_COUNT; i++) {
        for (j = 0; j < SHAPE_COUNT; j++) {
            printf("Shape %d at (%d, %d) with size %dx%d\n", i, shapes[i].x, shapes[i].y, shapes[i].w, shapes[i].h);
        }
    }
    shape_shift(shapes, SHAPE_COUNT);
    for (i = 0; i < SHAPE_COUNT; i++) {
        for (j = 0; j < SHAPE_COUNT; j++) {
            printf("Shape %d at (%d, %d) with size %dx%d\n", i, shapes[i].x, shapes[i].y, shapes[i].w, shapes[i].h);
        }
    }
    return 0;
}