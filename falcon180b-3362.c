//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 60
#define DELAY 100000
#define NUM_SHAPES 7

enum shape_type {
    CIRCLE = 0,
    SQUARE,
    TRIANGLE,
    DIAMOND,
    PLUS,
    X,
    STAR
};

struct shape {
    int x, y;
    enum shape_type type;
};

void draw_shape(struct shape shape) {
    switch (shape.type) {
        case CIRCLE:
            printf("O");
            break;
        case SQUARE:
            printf("[]");
            break;
        case TRIANGLE:
            printf("^");
            break;
        case DIAMOND:
            printf("<>");
            break;
        case PLUS:
            printf("+");
            break;
        case X:
            printf("X");
            break;
        case STAR:
            printf("*");
            break;
    }
}

void draw_row(struct shape *shapes, int num_shapes) {
    for (int i = 0; i < num_shapes; i++) {
        draw_shape(shapes[i]);
    }
    printf("\n");
}

void generate_shapes(struct shape *shapes, int num_shapes) {
    srand(time(0));
    for (int i = 0; i < num_shapes; i++) {
        shapes[i].type = rand() % NUM_SHAPES;
        shapes[i].x = rand() % WIDTH;
        shapes[i].y = rand() % HEIGHT;
    }
}

int main() {
    struct shape shapes[NUM_SHAPES];
    generate_shapes(shapes, NUM_SHAPES);

    while (1) {
        system("clear");
        draw_row(shapes, NUM_SHAPES);
        usleep(DELAY);
    }

    return 0;
}