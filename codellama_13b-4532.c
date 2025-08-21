//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LOCATIONS 10
#define MAX_DISTANCE 100

typedef struct {
    float lat;
    float lon;
} location_t;

location_t locations[NUM_LOCATIONS];

void initialize_locations(void) {
    for (int i = 0; i < NUM_LOCATIONS; i++) {
        locations[i].lat = (float)rand() / RAND_MAX * MAX_DISTANCE;
        locations[i].lon = (float)rand() / RAND_MAX * MAX_DISTANCE;
    }
}

float distance(location_t a, location_t b) {
    float dx = a.lat - b.lat;
    float dy = a.lon - b.lon;
    return sqrt(dx * dx + dy * dy);
}

void navigate(location_t current, location_t destination) {
    printf("Navigating from (%.2f, %.2f) to (%.2f, %.2f)...\n", current.lat, current.lon, destination.lat, destination.lon);

    float distance_to_destination = distance(current, destination);
    while (distance_to_destination > 0) {
        // Update current location
        current.lat += (float)rand() / RAND_MAX * 0.1;
        current.lon += (float)rand() / RAND_MAX * 0.1;

        // Calculate distance to destination
        distance_to_destination = distance(current, destination);

        // Print current location
        printf("Current location: (%.2f, %.2f)\n", current.lat, current.lon);

        // Sleep for 1 second
        sleep(1);
    }

    printf("Arrived at destination.\n");
}

int main() {
    srand(time(NULL));

    // Initialize locations
    initialize_locations();

    // Navigate to random destination
    navigate(locations[0], locations[rand() % NUM_LOCATIONS]);

    return 0;
}