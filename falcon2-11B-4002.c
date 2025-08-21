//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: dynamic
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
    int orientation;
} Position;

typedef struct {
    Position start;
    Position goal;
    int steps;
} Route;

void move(Position *pos, int x, int y, int orientation) {
    pos->x += x;
    pos->y += y;
    pos->orientation += orientation;
}

bool isGoalReached(Position *pos, Route route) {
    return pos->x == route.goal.x && pos->y == route.goal.y;
}

void simulate(Route route) {
    Position pos = route.start;
    for (int i = 0; i < route.steps; i++) {
        int x = 1;
        int y = 0;
        int orientation = 1;
        if (i % 2 == 0) {
            x = -1;
        }
        if (i % 3 == 0) {
            y = -1;
        }
        if (i % 4 == 0) {
            orientation = -1;
        }
        move(&pos, x, y, orientation);
        if (isGoalReached(&pos, route)) {
            break;
        }
    }
}

int main() {
    Route route = (Route){
       .start = {0, 0, 0},
       .goal = {100, 100, 0},
       .steps = 100
    };
    simulate(route);
    printf("Simulation Complete\n");
    return 0;
}