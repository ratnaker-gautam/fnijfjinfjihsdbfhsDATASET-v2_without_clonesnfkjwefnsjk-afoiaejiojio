//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX_LOCATIONS 100

struct Location {
    char name[32];
    double latitude;
    double longitude;
};

struct Route {
    struct Location *start;
    struct Location *end;
    double distance;
};

struct Location locations[MAX_LOCATIONS];
struct Route routes[MAX_LOCATIONS];
int num_locations = 0;
int num_routes = 0;

void add_location(char *name, double latitude, double longitude) {
    if (num_locations < MAX_LOCATIONS) {
        strcpy(locations[num_locations].name, name);
        locations[num_locations].latitude = latitude;
        locations[num_locations].longitude = longitude;
        num_locations++;
    }
}

void add_route(struct Location *start, struct Location *end, double distance) {
    if (num_routes < MAX_LOCATIONS) {
        routes[num_routes].start = start;
        routes[num_routes].end = end;
        routes[num_routes].distance = distance;
        num_routes++;
    }
}

double calculate_distance(struct Location *start, struct Location *end) {
    double dx = start->longitude - end->longitude;
    double dy = start->latitude - end->latitude;
    return sqrt(dx * dx + dy * dy);
}

void print_location(struct Location *location) {
    printf("%s: (%f, %f)\n", location->name, location->latitude, location->longitude);
}

void print_route(struct Route *route) {
    printf("Route from %s to %s: %.2f km\n", route->start->name, route->end->name, route->distance);
}

void print_all_locations() {
    for (int i = 0; i < num_locations; i++) {
        print_location(&locations[i]);
    }
}

void print_all_routes() {
    for (int i = 0; i < num_routes; i++) {
        print_route(&routes[i]);
    }
}

int main() {
    // Add some example locations.
    add_location("Home", 40.75, -73.99);
    add_location("Work", 40.73, -74.00);
    add_location("School", 40.72, -74.01);

    // Add some example routes.
    add_route(&locations[0], &locations[1], 5.0);
    add_route(&locations[1], &locations[2], 3.0);

    // Print all the locations.
    printf("Locations:\n");
    print_all_locations();

    // Print all the routes.
    printf("\nRoutes:\n");
    print_all_routes();

    return 0;
}