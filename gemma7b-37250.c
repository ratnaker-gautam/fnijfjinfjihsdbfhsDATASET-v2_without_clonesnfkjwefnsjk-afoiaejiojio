//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WAYPOINTS 10

typedef struct waypoint {
    int x;
    int y;
    char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS] = {
    {10, 10, "Start"},
    {20, 20, "First Stop"},
    {30, 30, "Second Stop"},
    {40, 40, "Third Stop"},
    {50, 50, "Final Destination"}
};

int main() {
    int current_waypoint = 0;
    char current_direction = 'N';

    // Display current location
    printf("Current position: (%d, %d)\n", waypoints[current_waypoint].x, waypoints[current_waypoint].y);

    // Simulate navigation
    while (current_waypoint < MAX_WAYPOINTS - 1) {
        // Calculate direction and distance to next waypoint
        int dx = waypoints[current_waypoint + 1].x - waypoints[current_waypoint].x;
        int dy = waypoints[current_waypoint + 1].y - waypoints[current_waypoint].y;
        int distance = sqrt(dx * dx + dy * dy);

        // Display direction and distance
        printf("Direction: %c, Distance: %d\n", current_direction, distance);

        // Turn and travel
        switch (current_direction) {
            case 'N':
                current_direction = 'E';
                break;
            case 'E':
                current_direction = 'S';
                break;
            case 'S':
                current_direction = 'W';
                break;
            case 'W':
                current_direction = 'N';
                break;
        }

        // Increment current waypoint
        current_waypoint++;
    }

    // Display final destination
    printf("Final destination: (%d, %d)\n", waypoints[current_waypoint].x, waypoints[current_waypoint].y);

    return 0;
}