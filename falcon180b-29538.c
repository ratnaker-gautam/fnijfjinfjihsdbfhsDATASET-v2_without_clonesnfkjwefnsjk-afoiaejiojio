//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_POINTS 10

struct Point {
    double latitude;
    double longitude;
};

void generateRandomPoints(struct Point points[NUM_POINTS]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].latitude = rand() % 90 - 45;
        points[i].longitude = rand() % 180 - 90;
    }
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double earthRadius = 6371; // Earth's radius in km
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return earthRadius * c;
}

void printPoints(struct Point points[NUM_POINTS]) {
    for (int i = 0; i < NUM_POINTS; i++) {
        printf("Point %d: (%f, %f)\n", i + 1, points[i].latitude, points[i].longitude);
    }
}

int main() {
    struct Point points[NUM_POINTS];
    generateRandomPoints(points);
    printf("Random points generated:\n");
    printPoints(points);

    int startIndex, endIndex;
    printf("Enter start and end point indices: ");
    scanf("%d %d", &startIndex, &endIndex);

    double totalDistance = 0;
    for (int i = 0; i < NUM_POINTS - 1; i++) {
        totalDistance += distance(points[i].latitude, points[i].longitude, points[i + 1].latitude, points[i + 1].longitude);
    }

    printf("Total distance of the route: %.2f km\n", totalDistance);

    return 0;
}