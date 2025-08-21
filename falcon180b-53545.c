//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0

struct {
    double lat;
    double lon;
    char *name;
} locations[] = {
    {37.774929, -122.419416, "San Francisco"},
    {40.712776, -74.005974, "New York"},
    {34.052235, -118.243683, "Los Angeles"},
    {51.507351, -0.127758, "London"},
    {35.689500, 139.691710, "Tokyo"}
};

int num_locations = sizeof(locations) / sizeof(locations[0]);

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

int main() {
    srand(time(NULL));
    int start_index = rand() % num_locations;
    int end_index = rand() % num_locations;
    while (start_index == end_index) {
        end_index = rand() % num_locations;
    }

    printf("Starting location: %s\n", locations[start_index].name);
    printf("Destination: %s\n", locations[end_index].name);

    double start_lat = locations[start_index].lat;
    double start_lon = locations[start_index].lon;
    double end_lat = locations[end_index].lat;
    double end_lon = locations[end_index].lon;

    double distance_km = distance(start_lat, start_lon, end_lat, end_lon);
    printf("Distance: %.2f km\n", distance_km);

    return 0;
}