//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 128
#define MAP_HEIGHT 64

#define CAR_X 10
#define CAR_Y 10

#define DEST_X 60
#define DEST_Y 40

#define MAP_CHAR_ROAD 'R'
#define MAP_CHAR_GRASS 'G'

typedef struct Point {
    int x;
    int y;
} Point;

void draw_map(Point, Point);

int main() {
    Point current_position = { CAR_X, CAR_Y };
    Point destination = { DEST_X, DEST_Y };

    draw_map(current_position, destination);

    return 0;
}

void draw_map(Point current_position, Point destination) {
    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            if (x == current_position.x && y == current_position.y) {
                printf("C");
            } else if (x == destination.x && y == destination.y) {
                printf("D");
            } else if (x == destination.x - 1 && y == destination.y) {
                printf("L");
            } else if (x == destination.x + 1 && y == destination.y) {
                printf("R");
            } else if (x == destination.x && y == destination.y - 1) {
                printf("U");
            } else if (x == destination.x && y == destination.y + 1) {
                printf("D");
            } else {
                printf("%c", MAP_CHAR_GRASS);
            }
        }

        printf("\n");
    }
}