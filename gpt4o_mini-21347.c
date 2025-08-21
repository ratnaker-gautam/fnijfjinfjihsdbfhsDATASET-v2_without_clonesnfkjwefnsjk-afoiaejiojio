//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Route;

void initializeRoute(Route *route) {
    route->count = 0;
}

void addLocation(Route *route, const char *name, float latitude, float longitude) {
    if (route->count < MAX_LOCATIONS) {
        strncpy(route->locations[route->count].name, name, MAX_NAME_LENGTH);
        route->locations[route->count].latitude = latitude;
        route->locations[route->count].longitude = longitude;
        route->count++;
    } else {
        printf("Max locations reached.\n");
    }
}

void printRoute(const Route *route) {
    for (int i = 0; i < route->count; i++) {
        printf("Location %d: %s (Lat: %.2f, Long: %.2f)\n", i + 1,
                route->locations[i].name,
                route->locations[i].latitude,
                route->locations[i].longitude);
    }
}

void navigate(Route *route) {
    if (route->count == 0) {
        printf("No locations in the route. Please add locations first.\n");
        return;
    }
    
    printf("Starting navigation:\n");
    
    for (int i = 0; i < route->count - 1; i++) {
        printf("From %s to %s\n", route->locations[i].name, route->locations[i + 1].name);
        
        if (i % 2 == 0) {
            printf("  - Turn left at %s\n", route->locations[i].name);
        } else {
            printf("  - Turn right at %s\n", route->locations[i].name);
        }
    }
    printf("You have reached your destination: %s\n", route->locations[route->count - 1].name);
}

int main() {
    Route myRoute;
    initializeRoute(&myRoute);
    
    addLocation(&myRoute, "Home", 34.0522, -118.2437);
    addLocation(&myRoute, "Downtown", 34.0407, -118.2468);
    addLocation(&myRoute, "Park", 34.0585, -118.2499);
    addLocation(&myRoute, "Museum", 34.0634, -118.2534);
    addLocation(&myRoute, "Restaurant", 34.0642, -118.2549);
    
    printf("Route:\n");
    printRoute(&myRoute);
    
    navigate(&myRoute);
    
    return 0;
}