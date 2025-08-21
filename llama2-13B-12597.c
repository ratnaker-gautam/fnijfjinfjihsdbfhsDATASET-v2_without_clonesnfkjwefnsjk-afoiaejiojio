//LLAMA2-13B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define SHAPE_COUNT 5
#define SHAPE_SIZE 10

typedef struct shape {
    char name[20];
    int x, y;
    int width, height;
} shape_t;

shape_t shapes[SHAPE_COUNT] = {
    {"square", 10, 10, 10, 10},
    {"circle", 20, 20, 5, 5},
    {"triangle", 30, 30, 5, 10},
    {"rhombus", 40, 40, 10, 15},
    {"star", 50, 50, 5, 5}
};

int main() {
    srand(time(NULL));

    for (int i = 0; i < SHAPE_COUNT; i++) {
        shape_t *shape = &shapes[i];

        printf("Shape %d: %s (%d, %d) with %dx%d pixels\n",
               i, shape->name, shape->x, shape->y, shape->width, shape->height);

        // Shape-shift the current shape
        switch (rand() % 5) {
            case 0: // Move left
                shape->x -= 5;
                break;
            case 1: // Move right
                shape->x += 5;
                break;
            case 2: // Move up
                shape->y -= 5;
                break;
            case 3: // Move down
                shape->y += 5;
                break;
            case 4: // Rotate
                shape->x += (rand() % 10) - 5;
                shape->y += (rand() % 10) - 5;
                break;
        }
    }

    return 0;
}