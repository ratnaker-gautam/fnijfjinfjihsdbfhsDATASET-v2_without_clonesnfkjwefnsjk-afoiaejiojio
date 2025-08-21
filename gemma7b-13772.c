//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WAYPOINTS 50

typedef struct waypoint {
    int x;
    int y;
    char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS];

int main() {
    // Initialize the waypoint list
    for (int i = 0; i < MAX_WAYPOINTS; i++) {
        waypoints[i].x = -1;
        waypoints[i].y = -1;
        waypoints[i].name[0] = '\0';
    }

    // Create a few waypoints
    waypoints[0].x = 10;
    waypoints[0].y = 10;
    waypoints[0].name[0] = 'H';

    waypoints[1].x = 20;
    waypoints[1].y = 20;
    waypoints[1].name[0] = 'A';

    waypoints[2].x = 30;
    waypoints[2].y = 30;
    waypoints[2].name[0] = 'C';

    // Simulate GPS navigation
    time_t t = time(NULL);
    while (time(NULL) - t < 5) {
        // Calculate the current position
        int x = rand() % 50;
        int y = rand() % 50;

        // Display the current position
        printf("Current position: (%d, %d)\n", x, y);

        // Find the closest waypoint
        int closest_waypoint = -1;
        int min_distance = MAX_WAYPOINTS;
        for (int i = 0; i < MAX_WAYPOINTS; i++) {
            if (waypoints[i].x != -1 && waypoints[i].y != -1) {
                int distance = abs(x - waypoints[i].x) + abs(y - waypoints[i].y);
                if (distance < min_distance) {
                    closest_waypoint = i;
                    min_distance = distance;
                }
            }
        }

        // Display the closest waypoint
        if (closest_waypoint != -1) {
            printf("Closest waypoint: %s\n", waypoints[closest_waypoint].name);
        }

        // Sleep for a while
        sleep(1);
    }

    return 0;
}