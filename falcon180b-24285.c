//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_SHAPES 5
#define DELAY 100

typedef struct {
    int x, y;
    char shape;
} Shape;

void init_shapes(Shape shapes[MAX_SHAPES]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_SHAPES; i++) {
        shapes[i].x = rand() % WIDTH;
        shapes[i].y = rand() % HEIGHT;
        shapes[i].shape = 'A' + i;
    }
}

void draw_shape(Shape shape) {
    printf("%c", shape.shape);
}

void move_shapes(Shape shapes[MAX_SHAPES]) {
    for (int i = 0; i < MAX_SHAPES; i++) {
        int new_x = shapes[i].x + 1;
        int new_y = shapes[i].y;

        if (new_x >= WIDTH) {
            new_x = 0;
            new_y++;
        }

        if (new_y >= HEIGHT) {
            new_y = 0;
        }

        shapes[i].x = new_x;
        shapes[i].y = new_y;
    }
}

int main() {
    Shape shapes[MAX_SHAPES];
    init_shapes(shapes);

    while (1) {
        system("clear");
        for (int i = 0; i < MAX_SHAPES; i++) {
            draw_shape(shapes[i]);
        }
        printf("\n");

        move_shapes(shapes);

        usleep(DELAY * 1000);
    }

    return 0;
}