//LLAMA2-13B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SHAPE_COUNT 5
#define SHAPE_TYPES "rectangle triangle square circle pentagon"

typedef struct shape {
    char name[20];
    int x, y, w, h;
} shape_t;

shape_t shapes[SHAPE_COUNT] = {
    {"rectangle", 10, 20, 30, 40},
    {"triangle", 50, 25, 20, 10},
    {"square", 100, 100, 20, 20},
    {"circle", 150, 50, 20, 0},
    {"pentagon", 200, 100, 20, 10}
};

void change_shape(shape_t *shape) {
    srand(time(NULL));
    int new_x = shape->x + (rand() % (shape->w - shape->x)) - (shape->w / 2);
    int new_y = shape->y + (rand() % (shape->h - shape->y)) - (shape->h / 2);

    switch (shape->name[0]) {
        case 'R':
            new_x = shape->x + (rand() % (shape->w - shape->x)) - (shape->w / 2);
            new_y = shape->y + (rand() % (shape->h - shape->y)) - (shape->h / 2);
            break;
        case 'T':
            new_x = shape->x + (rand() % (shape->w - shape->x)) - (shape->w / 2);
            new_y = shape->y + (rand() % (shape->h - shape->y)) - (shape->h / 2);
            break;
        case 'S':
            new_x = shape->x + (rand() % (shape->w - shape->x)) - (shape->w / 2);
            new_y = shape->y + (rand() % (shape->h - shape->y)) - (shape->h / 2);
            break;
        case 'C':
            new_x = shape->x + (rand() % (shape->w - shape->x)) - (shape->w / 2);
            new_y = shape->y + (rand() % (shape->h - shape->y)) - (shape->h / 2);
            break;
        case 'P':
            new_x = shape->x + (rand() % (shape->w - shape->x)) - (shape->w / 2);
            new_y = shape->y + (rand() % (shape->h - shape->y)) - (shape->h / 2);
            break;
        default:
            break;
    }

    shape->x = new_x;
    shape->y = new_y;
}

int main() {
    int i;
    for (i = 0; i < SHAPE_COUNT; i++) {
        change_shape(&shapes[i]);
        printf("%s is now at (%d, %d)\n", shapes[i].name, shapes[i].x, shapes[i].y);
    }

    return 0;
}