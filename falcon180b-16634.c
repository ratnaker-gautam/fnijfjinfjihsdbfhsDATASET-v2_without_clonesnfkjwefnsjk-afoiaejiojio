//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define MAX_ROUTES 100

typedef struct {
    double latitude;
    double longitude;
    int id;
} Location;

typedef struct {
    int start_id;
    int end_id;
    double distance;
    int duration;
} Route;

Location locations[MAX_LOCATIONS];
Route routes[MAX_ROUTES];

int num_locations = 0;
int num_routes = 0;

void add_location(double lat, double lon, int id) {
    locations[num_locations].latitude = lat;
    locations[num_locations].longitude = lon;
    locations[num_locations].id = id;
    num_locations++;
}

void add_route(int start_id, int end_id, double distance, int duration) {
    routes[num_routes].start_id = start_id;
    routes[num_routes].end_id = end_id;
    routes[num_routes].distance = distance;
    routes[num_routes].duration = duration;
    num_routes++;
}

void print_locations() {
    printf("Locations:\n");
    for (int i = 0; i < num_locations; i++) {
        printf("ID: %d\n", locations[i].id);
        printf("Latitude: %.2f\n", locations[i].latitude);
        printf("Longitude: %.2f\n", locations[i].longitude);
        printf("\n");
    }
}

void print_routes() {
    printf("Routes:\n");
    for (int i = 0; i < num_routes; i++) {
        printf("Start ID: %d\n", routes[i].start_id);
        printf("End ID: %d\n", routes[i].end_id);
        printf("Distance: %.2f\n", routes[i].distance);
        printf("Duration: %d\n", routes[i].duration);
        printf("\n");
    }
}

int main() {
    // Add locations
    add_location(37.7749, -122.4194, 1); // San Francisco
    add_location(40.7128, -74.0060, 2); // New York
    add_location(34.0522, -118.2437, 3); // Los Angeles

    // Add routes
    add_route(1, 2, 4131.07, 42); // San Francisco to New York
    add_route(2, 3, 2475.27, 24); // New York to Los Angeles
    add_route(3, 1, 4131.07, 42); // Los Angeles to San Francisco

    print_locations();
    print_routes();

    return 0;
}