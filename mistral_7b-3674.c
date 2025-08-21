//MISTRAL-7B DATASET v1.0 Category: Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIDE 5

typedef struct {
    int x, y;
} Point;

void printTriangle(Point vertices[3]) {
    printf("%d %d\n", vertices[0].x, vertices[0].y);
    printf("%d %d\n", vertices[1].x, vertices[1].y);
    printf("%d %d\n", vertices[2].x, vertices[2].y);
}

void shiftTriangle(Point vertices[3], int shiftX, int shiftY) {
    for (int i = 0; i < 3; i++) {
        vertices[i].x += shiftX;
        vertices[i].y += shiftY;
    }
}

int main() {
    srand(time(NULL));

    Point vertices[3];

    vertices[0].x = SIDE / 2;
    vertices[0].y = 0;

    vertices[1].x = 0;
    vertices[1].y = SIDE;

    vertices[2].x = SIDE;
    vertices[2].y = SIDE;

    int shiftX = rand() % 2 * 2 - 1;
    int shiftY = rand() % 2 * 2 - 1;

    printf("Initial triangle:\n");
    printTriangle(vertices);

    shiftTriangle(vertices, shiftX, shiftY);

    printf("\nShifted triangle:\n");
    printTriangle(vertices);

    return 0;
}