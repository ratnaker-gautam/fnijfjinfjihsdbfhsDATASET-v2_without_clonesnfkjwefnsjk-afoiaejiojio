//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_SHAPES 5
#define SHAPE_SIZE 3

typedef struct {
    int x, y;
} point;

typedef struct {
    char symbol;
    point loc;
} shape;

shape shapes[NUM_SHAPES] = {
    {'O', {1, 1}},
    {'X', {5, 5}},
    {'S', {10, 2}},
    {'T', {15, 4}},
    {'L', {19, 6}}
};

point get_random_point() {
    point p;
    p.x = rand() % (WIDTH - SHAPE_SIZE + 1) + 1;
    p.y = rand() % (HEIGHT - SHAPE_SIZE + 1) + 1;
    return p;
}

void print_board(shape shapes[]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", ' ');
        }
        printf("\n");
        for (j = 0; j < WIDTH; j++) {
            int is_shape = 0;
            for (int k = 0; k < NUM_SHAPES; k++) {
                if (shapes[k].loc.x == j && shapes[k].loc.y == i) {
                    printf("%c", shapes[k].symbol);
                    is_shape = 1;
                    break;
                }
            }
            if (!is_shape) {
                printf("%c", ' ');
            }
        }
        printf("\n");
    }
}

void move_shapes() {
    shape temp;
    for (int i = 0; i < NUM_SHAPES; i++) {
        shapes[i] = shapes[i + 1];
        if (i == NUM_SHAPES - 1) {
            shapes[i] = (shape) {
                .symbol = shapes[0].symbol,
                .loc = get_random_point()
            };
        }
    }
}

int main() {
    srand(time(NULL));
    shape shapes[NUM_SHAPES];

    for (int i = 0; i < NUM_SHAPES; i++) {
        shapes[i] = (shape) {
            .symbol = shapes[i % NUM_SHAPES].symbol,
            .loc = get_random_point()
        };
    }

    while (1) {
        system("clear");
        print_board(shapes);
        move_shapes();
        sleep(1);
    }

    return 0;
}