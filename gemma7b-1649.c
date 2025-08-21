//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WAYPOINTS 10

typedef struct waypoint {
    double x;
    double y;
    double z;
    char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS];

void initializeWaypoints() {
    for (int i = 0; i < MAX_WAYPOINTS; i++) {
        waypoints[i].x = 0.0;
        waypoints[i].y = 0.0;
        waypoints[i].z = 0.0;
        waypoints[i].name[0] = '\0';
    }
}

void addWaypoint(double x, double y, double z, char *name) {
    for (int i = 0; i < MAX_WAYPOINTS; i++) {
        if (waypoints[i].name[0] == '\0') {
            waypoints[i].x = x;
            waypoints[i].y = y;
            waypoints[i].z = z;
            strcpy(waypoints[i].name, name);
            return;
        }
    }

    printf("Error: Waypoint limit exceeded.\n");
}

void printWaypoints() {
    for (int i = 0; i < MAX_WAYPOINTS; i++) {
        if (waypoints[i].name[0] != '\0') {
            printf("%s: (%f, %f, %f)\n", waypoints[i].name, waypoints[i].x, waypoints[i].y, waypoints[i].z);
        }
    }
}

int main() {
    initializeWaypoints();

    addWaypoint(1.2, 2.3, 3.4, "Home");
    addWaypoint(4.5, 5.6, 6.7, "Work");
    addWaypoint(7.8, 8.9, 9.0, "School");

    printWaypoints();

    return 0;
}