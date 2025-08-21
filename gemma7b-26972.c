//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WAYPOINTS 10

typedef struct waypoint {
    int x;
    int y;
    char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS] = {
    {1, 1, "Home"},
    {10, 10, "Office"},
    {20, 20, "Mall"},
    {30, 30, "Park"},
    {40, 40, "School"}
};

void draw_map() {
    int x, y;
    for (x = 0; x < 50; x++) {
        for (y = 0; y < 50; y++) {
            if (x == waypoints[0].x && y == waypoints[0].y) {
                printf("O ");
            } else if (x == waypoints[1].x && y == waypoints[1].y) {
                printf("X ");
            } else if (x == waypoints[2].x && y == waypoints[2].y) {
                printf("M ");
            } else if (x == waypoints[3].x && y == waypoints[3].y) {
                printf("P ");
            } else if (x == waypoints[4].x && y == waypoints[4].y) {
                printf("S ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    time_t t = time(NULL);
    srand(t);

    draw_map();

    return 0;
}