//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define ROWS 10
#define COLS 10
#define MAX_SHAPES 100

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Shape;

Shape shapes[MAX_SHAPES];
int num_shapes = 0;

void generateRandomShape() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int width = rand() % (WIDTH - x) + 1;
    int height = rand() % (HEIGHT - y) + 1;

    shapes[num_shapes].x = x;
    shapes[num_shapes].y = y;
    shapes[num_shapes].width = width;
    shapes[num_shapes].height = height;

    num_shapes++;
}

void drawShape(Shape shape) {
    int i;
    for (i = 0; i < shape.width; i++) {
        printf("#");
    }
    printf("\n");
}

void drawShapes() {
    int i;
    for (i = 0; i < num_shapes; i++) {
        drawShape(shapes[i]);
    }
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_SHAPES; i++) {
        generateRandomShape();
    }

    int choice;
    while (1) {
        system("clear");
        drawShapes();
        printf("\nPress 1 to generate new shapes\nPress 2 to exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            for (i = 0; i < num_shapes; i++) {
                shapes[i].x = rand() % WIDTH;
                shapes[i].y = rand() % HEIGHT;
            }
        } else if (choice == 2) {
            exit(0);
        }
    }

    return 0;
}