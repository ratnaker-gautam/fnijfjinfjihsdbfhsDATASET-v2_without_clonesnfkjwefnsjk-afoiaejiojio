//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
    int angle;
} Point;

typedef struct {
    Point start;
    Point goal;
} Path;

void move(Path* path, int steps) {
    Point current = path->start;
    Point next = path->goal;

    for (int i = 0; i < steps; i++) {
        printf("Moving %d steps forward...\n", steps);
        current.x += 1;
        current.y += 1;
        if (current.x > next.x) {
            current.x = next.x;
        }
        if (current.y > next.y) {
            current.y = next.y;
        }
    }

    printf("Reached goal!\n");
}

int main() {
    Path path = {
       .start = {
           .x = 0,
           .y = 0,
           .angle = 0,
        },
       .goal = {
           .x = 3,
           .y = 3,
           .angle = 90,
        },
    };

    move(&path, 9);

    return 0;
}