//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: unmistakable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <limits.h>
#include <signal.h>

// Function to calculate distance between two points
double calculateDistance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to get the direction from one point to another
char* getDirection(double x1, double y1, double x2, double y2) {
    double angle = atan2(y2 - y1, x2 - x1) * 180 / M_PI;
    if (angle < 0) {
        angle += 360;
    }
    if (angle > 360) {
        angle -= 360;
    }
    char direction[20];
    sprintf(direction, "%.1f degrees", angle);
    return direction;
}

// Function to simulate GPS navigation
void gpsNavigationSimulation() {
    int N;
    printf("Enter the number of waypoints: ");
    scanf("%d", &N);

    double x1, y1, x2, y2;
    printf("Enter the coordinates of the first waypoint (x1, y1): ");
    scanf("%lf %lf", &x1, &y1);
    printf("Enter the coordinates of the second waypoint (x2, y2): ");
    scanf("%lf %lf", &x2, &y2);

    // Calculate the distance between the two waypoints
    double distance = calculateDistance(x1, y1, x2, y2);
    printf("The distance between the two waypoints is: %.2f km\n", distance / 1000.0);

    // Get the direction from the first waypoint to the second waypoint
    char* direction = getDirection(x1, y1, x2, y2);
    printf("The direction from the first waypoint to the second waypoint is: %s\n", direction);

    // Simulate the GPS navigation
    int i;
    for (i = 1; i <= N; i++) {
        printf("Waypoint %d: %s\n", i, direction);
    }
}

int main() {
    gpsNavigationSimulation();
    return 0;
}