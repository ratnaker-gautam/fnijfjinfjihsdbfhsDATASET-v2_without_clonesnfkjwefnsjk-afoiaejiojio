//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0 // Earth radius in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

double to_radians(double degrees) {
    return degrees * (M_PI / 180.0);
}

double calculate_distance(Location loc1, Location loc2) {
    double lat1 = to_radians(loc1.latitude);
    double lat2 = to_radians(loc2.latitude);
    double delta_lat = to_radians(loc2.latitude - loc1.latitude);
    double delta_lon = to_radians(loc2.longitude - loc1.longitude);

    double a = sin(delta_lat / 2) * sin(delta_lat / 2) +
               cos(lat1) * cos(lat2) *
               sin(delta_lon / 2) * sin(delta_lon / 2);

    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c; // Distance in kilometers
}

void add_location(const char *name, double latitude, double longitude) {
    if (location_count < MAX_LOCATIONS) {
        strncpy(locations[location_count].name, name, 50);
        locations[location_count].latitude = latitude;
        locations[location_count].longitude = longitude;
        location_count++;
    } else {
        printf("Max locations reached!\n");
    }
}

void list_locations() {
    printf("\nList of Locations:\n");
    for (int i = 0; i < location_count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

void find_route(const char *start_name, const char *end_name) {
    Location start, end;
    int found_start = 0, found_end = 0;

    for (int i = 0; i < location_count; i++) {
        if (strcmp(locations[i].name, start_name) == 0) {
            start = locations[i];
            found_start = 1;
        }
        if (strcmp(locations[i].name, end_name) == 0) {
            end = locations[i];
            found_end = 1;
        }
    }

    if (found_start && found_end) {
        double distance = calculate_distance(start, end);
        printf("Route from %s to %s: %.2f km\n", start.name, end.name, distance);
    } else {
        if (!found_start) {
            printf("Start location %s not found!\n", start_name);
        }
        if (!found_end) {
            printf("End location %s not found!\n", end_name);
        }
    }
}

int main() {
    add_location("Home", 34.0522, -118.2437); // Los Angeles, CA
    add_location("Work", 34.0634, -118.2452); // Los Angeles, CA
    add_location("Park", 34.0242, -118.4965); // Santa Monica, CA
    add_location("Cafe", 34.0200, -118.4912); // Santa Monica, CA
    add_location("Mall", 34.0700, -118.4044); // Los Angeles, CA

    int choice;
    char start_name[50], end_name[50];

    do {
        printf("\nGPS Navigation System\n");
        printf("1. List Locations\n");
        printf("2. Find Route\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                list_locations();
                break;
            case 2:
                printf("Enter start location name: ");
                scanf("%s", start_name);
                printf("Enter end location name: ");
                scanf("%s", end_name);
                find_route(start_name, end_name);
                break;
            case 3:
                printf("Exiting the GPS Navigation System.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}