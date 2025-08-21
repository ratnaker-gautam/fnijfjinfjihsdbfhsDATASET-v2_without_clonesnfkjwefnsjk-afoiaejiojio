//LLAMA2-13B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SHAPES 5
#define MAX_SIZE 10

typedef struct shape {
    char name[20];
    int size;
} shape_t;

shape_t shapes[] = {
    {"circle", 5},
    {"square", 4},
    {"triangle", 3},
    {"rectangle", 6},
    {"rhombus", 7}
};

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_SHAPES; i++) {
        printf("Shape %d: %s (%d x %d)\n", i, shapes[i].name, shapes[i].size, shapes[i].size);
    }

    int shape_index = rand() % MAX_SHAPES;
    shape_t *current_shape = &shapes[shape_index];

    while (1) {
        int new_size = rand() % (current_shape->size + 1);

        if (new_size == 1) {
            current_shape = &shapes[shape_index];
            continue;
        }

        if (new_size > current_shape->size) {
            current_shape->size = new_size;
            printf("Shape %d grew to %d\n", shape_index, current_shape->size);
        } else {
            current_shape->size = new_size;
            printf("Shape %d shrunk to %d\n", shape_index, current_shape->size);
        }

        if (current_shape->size == 1) {
            break;
        }
    }

    return 0;
}