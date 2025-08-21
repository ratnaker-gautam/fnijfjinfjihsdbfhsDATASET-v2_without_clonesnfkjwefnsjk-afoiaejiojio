//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat;
    double lon;
} Coord;

Coord current_location;
Coord destination;

double distance(Coord a, Coord b) {
    double dlat = a.lat - b.lat;
    double dlon = a.lon - b.lon;
    return sqrt(pow(dlat, 2) + pow(dlon, 2)) * 6371; // Earth's radius in kilometers
}

void move(double speed, double heading) {
    double dlat = speed * sin(heading);
    double dlon = speed * cos(heading);
    current_location.lat += dlat;
    current_location.lon += dlon;
}

int main() {
    srand(time(NULL));
    current_location.lat = rand() % 90 - 45;
    current_location.lon = rand() % 180 - 90;

    printf("Current location: %.2f°N %.2f°E\n", current_location.lat, current_location.lon);

    while (1) {
        system("clear");
        printf("Current location: %.2f°N %.2f°E\n", current_location.lat, current_location.lon);
        printf("Destination: ");
        scanf("%lf %lf", &destination.lat, &destination.lon);

        double distance_to_destination = distance(current_location, destination);
        printf("Distance to destination: %.2f km\n", distance_to_destination);

        if (distance_to_destination < 1) {
            printf("Arrived at destination!\n");
            break;
        }

        double speed = 100;
        double heading = atan2(destination.lon - current_location.lon, destination.lat - current_location.lat);
        move(speed, heading);

        usleep(100000); // Simulate movement
    }

    return 0;
}