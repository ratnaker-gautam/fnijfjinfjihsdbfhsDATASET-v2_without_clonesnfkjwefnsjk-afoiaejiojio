//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    double lat;
    double lon;
} Location;

void init_location(Location *loc) {
    loc->lat = rand() % 180 - 90;
    loc->lon = rand() % 360 - 180;
}

double distance(Location a, Location b) {
    double dlat = a.lat - b.lat;
    double dlon = a.lon - b.lon;
    return sqrt(pow(dlat, 2) + pow(dlon, 2));
}

void print_location(Location loc) {
    printf("Latitude: %.2f\nLongitude: %.2f\n", loc.lat, loc.lon);
}

int main() {
    srand(time(NULL));
    Location current_location, destination;
    init_location(&current_location);
    init_location(&destination);

    printf("Current location: ");
    print_location(current_location);
    printf("Destination: ");
    print_location(destination);

    double distance_traveled = 0;
    while (distance(current_location, destination) > 0) {
        double step_size = 0.1;
        double new_lat = current_location.lat + (destination.lat - current_location.lat) * step_size;
        double new_lon = current_location.lon + (destination.lon - current_location.lon) * step_size;
        current_location.lat = new_lat;
        current_location.lon = new_lon;
        distance_traveled += step_size;
        printf("Current location: ");
        print_location(current_location);
        printf("Distance traveled: %.2f\n", distance_traveled);
    }

    printf("Arrived at destination!\n");
    return 0;
}