//LLAMA2-13B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SHAPE_COUNT 5
#define SHAPE_TYPES {"square", "circle", "triangle", "rhombus", "star"}

typedef struct shape {
    char type[20];
    int x, y;
    int size;
} shape_t;

shape_t shapes[SHAPE_COUNT] = {
    {"square", 100, 100, 50},
    {"circle", 200, 200, 30},
    {"triangle", 300, 300, 40},
    {"rhombus", 400, 400, 50},
    {"star", 500, 500, 60}
};

int main() {
    srand(time(NULL));

    for (int i = 0; i < SHAPE_COUNT; i++) {
        shape_t *shape = &shapes[i];

        // Shape-shift the current shape
        switch (i) {
            case 0: // Square
                shape->x = rand() % (1000 - 100) + 100;
                shape->y = rand() % (1000 - 100) + 100;
                break;
            case 1: // Circle
                shape->x = rand() % (1000 - 200) + 200;
                shape->y = rand() % (1000 - 200) + 200;
                shape->size = rand() % (300 - 200) + 200;
                break;
            case 2: // Triangle
                shape->x = rand() % (1000 - 300) + 300;
                shape->y = rand() % (1000 - 300) + 300;
                shape->size = rand() % (400 - 300) + 300;
                break;
            case 3: // Rhombus
                shape->x = rand() % (1000 - 400) + 400;
                shape->y = rand() % (1000 - 400) + 400;
                shape->size = rand() % (500 - 400) + 400;
                break;
            case 4: // Star
                shape->x = rand() % (1000 - 500) + 500;
                shape->y = rand() % (1000 - 500) + 500;
                shape->size = rand() % (600 - 500) + 500;
                break;
        }

        // Print the new shape
        printf("Shape: %s (%d, %d) size: %d\n", shape->type, shape->x, shape->y, shape->size);
    }

    return 0;
}