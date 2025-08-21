//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0

struct Point {
    double latitude;
    double longitude;
};

double distance(struct Point p1, struct Point p2) {
    double dLat = p2.latitude - p1.latitude;
    double dLon = p2.longitude - p1.longitude;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(p1.latitude) * cos(p2.latitude) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void main() {
    struct Point currentLocation, destination;
    char choice;
    double distanceTraveled = 0.0;

    printf("GPS Navigation Simulation\n\n");

    // Set current location
    printf("Enter current location (latitude, longitude): ");
    scanf("%lf %lf", &currentLocation.latitude, &currentLocation.longitude);

    // Set destination
    printf("Enter destination (latitude, longitude): ");
    scanf("%lf %lf", &destination.latitude, &destination.longitude);

    // Main loop
    do {
        // Calculate distance traveled
        distanceTraveled += 0.1;
        double distanceRemaining = distance(currentLocation, destination) - distanceTraveled;

        // Print progress
        printf("\rDistance to destination: %.2lf km (%d%% complete)", distanceRemaining, (int)(100.0 * distanceTraveled / distance(currentLocation, destination)));

        // Check if arrived at destination
        if (distanceRemaining <= 0.1) {
            printf("\nArrived at destination!\n");
            break;
        }

        // Ask for direction
        printf("\nEnter direction (f/b/l/r): ");
        scanf(" %c", &choice);

        // Update location based on direction
        switch (choice) {
            case 'f':
                currentLocation.latitude += 0.1;
                break;
            case 'b':
                currentLocation.latitude -= 0.1;
                break;
            case 'l':
                currentLocation.longitude += 0.1;
                break;
            case 'r':
                currentLocation.longitude -= 0.1;
                break;
            default:
                printf("Invalid direction.\n");
        }

    } while (1);

    return 0;
}