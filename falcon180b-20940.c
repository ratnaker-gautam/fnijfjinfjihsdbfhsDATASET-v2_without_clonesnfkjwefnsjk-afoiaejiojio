//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LOCATIONS 5
#define MAX_DISTANCE 1000

struct location {
    double latitude;
    double longitude;
    char name[50];
};

double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    double earth_radius = 6371; // in kilometers
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return earth_radius * c;
}

void print_location(struct location loc) {
    printf("Name: %s\n", loc.name);
    printf("Latitude: %.4f\n", loc.latitude);
    printf("Longitude: %.4f\n", loc.longitude);
}

int main() {
    srand(time(NULL));

    struct location locations[NUM_LOCATIONS];
    for (int i = 0; i < NUM_LOCATIONS; i++) {
        locations[i].latitude = rand() % 90 + 1;
        locations[i].longitude = rand() % 180 + 1;
        sprintf(locations[i].name, "Location %d", i + 1);
    }

    int start_index = rand() % NUM_LOCATIONS;
    struct location start_location = locations[start_index];

    double min_distance = MAX_DISTANCE;
    int min_distance_index = -1;

    for (int i = 0; i < NUM_LOCATIONS; i++) {
        if (i == start_index)
            continue;

        double distance = calculate_distance(start_location.latitude, start_location.longitude, locations[i].latitude, locations[i].longitude);
        if (distance < min_distance) {
            min_distance = distance;
            min_distance_index = i;
        }
    }

    struct location destination = locations[min_distance_index];
    printf("Starting location: %s\n", start_location.name);
    printf("Destination: %s\n", destination.name);
    printf("Distance: %.2f kilometers\n", min_distance);

    return 0;
}