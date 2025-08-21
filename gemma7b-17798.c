//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: high level of detail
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
    {10, 10, "Start"},
    {20, 10, "Intersection A"},
    {30, 10, "Intersection B"},
    {40, 10, "Intersection C"},
    {50, 10, "Destination"}
};

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get the current position
    int current_x = rand() % MAX_WAYPOINTS;
    int current_y = rand() % MAX_WAYPOINTS;

    // Print the current position
    printf("Current position: (%d, %d)\n", waypoints[current_x].x, waypoints[current_y].y);

    // Calculate the direction to the destination
    int direction = (waypoints[current_x].x - waypoints[current_y].x) * 10000 + waypoints[current_x].y - waypoints[current_y].y;

    // Print the direction
    printf("Direction: %d\n", direction);

    // Plot the course
    for (int i = 0; i < MAX_WAYPOINTS; i++) {
        if (waypoints[i].x == waypoints[current_x].x && waypoints[i].y == waypoints[current_x].y) {
            printf("-> ");
        } else {
            printf("  ");
        }
    }

    printf("\n");

    return 0;
}