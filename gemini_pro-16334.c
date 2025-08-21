//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define EARTH_RADIUS 6371.01
#define RAD_TO_DEG (180.0 / M_PI)
#define DEG_TO_RAD (M_PI / 180.0)

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

void generate_random_coordinate(Coordinate *coordinate) {
    coordinate->latitude = (double)(rand() % 180) - 90.0;
    coordinate->longitude = (double)(rand() % 360) - 180.0;
}

double calculate_distance(Coordinate from, Coordinate to) {
    double lat1 = from.latitude * DEG_TO_RAD;
    double lon1 = from.longitude * DEG_TO_RAD;
    double lat2 = to.latitude * DEG_TO_RAD;
    double lon2 = to.longitude * DEG_TO_RAD;

    double delta_lat = lat2 - lat1;
    double delta_lon = lon2 - lon1;

    double a = sin(delta_lat / 2.0) * sin(delta_lat / 2.0) +
                cos(lat1) * cos(lat2) *
                sin(delta_lon / 2.0) * sin(delta_lon / 2.0);

    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

    return EARTH_RADIUS * c;
}

int main() {
    srand(time(NULL));

    Coordinate current_location;
    generate_random_coordinate(&current_location);

    printf("Current Location: (%f, %f)\n", current_location.latitude, current_location.longitude);

    int num_destinations = 5;
    Coordinate destinations[num_destinations];
    for (int i = 0; i < num_destinations; i++) {
        generate_random_coordinate(&destinations[i]);
        printf("Destination %d: (%f, %f)\n", i + 1, destinations[i].latitude, destinations[i].longitude);
    }

    double distances[num_destinations];
    for (int i = 0; i < num_destinations; i++) {
        distances[i] = calculate_distance(current_location, destinations[i]);
        printf("Distance to Destination %d: %f km\n", i + 1, distances[i]);
    }

    int shortest_distance_index = 0;
    double shortest_distance = distances[0];
    for (int i = 1; i < num_destinations; i++) {
        if (distances[i] < shortest_distance) {
            shortest_distance_index = i;
            shortest_distance = distances[i];
        }
    }

    printf("Closest Destination: (%f, %f) at a distance of %f km\n", destinations[shortest_distance_index].latitude, destinations[shortest_distance_index].longitude, shortest_distance);

    return 0;
}