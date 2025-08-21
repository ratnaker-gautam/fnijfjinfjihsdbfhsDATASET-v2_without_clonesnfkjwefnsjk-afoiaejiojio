//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_POINTS 100
#define EARTH_RADIUS 6371 // Radius of the Earth in kilometers
#define PI 3.14159265358979323846

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_POINTS];
int location_count = 0;

void add_location(const char *name, double latitude, double longitude) {
    if (location_count >= MAX_POINTS) {
        printf("Location limit reached! Cannot add any more locations.\n");
        return;
    }
    
    strcpy(locations[location_count].name, name);
    locations[location_count].latitude = latitude;
    locations[location_count].longitude = longitude;
    location_count++;
}

double to_radians(double degree) {
    return degree * (PI / 180);
}

double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = to_radians(lat2 - lat1);
    double dlon = to_radians(lon2 - lon1);
    
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(to_radians(lat1)) * cos(to_radians(lat2)) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c; // in kilometers
    return distance;
}

void print_locations() {
    printf("Available Locations:\n");
    for (int i = 0; i < location_count; ++i) {
        printf("%s - Latitude: %.6f, Longitude: %.6f\n", 
                locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

void navigate(const char *start_name, const char *end_name) {
    Location *start = NULL;
    Location *end = NULL;

    for (int i = 0; i < location_count; i++) {
        if (strcmp(locations[i].name, start_name) == 0) {
            start = &locations[i];
        }
        if (strcmp(locations[i].name, end_name) == 0) {
            end = &locations[i];
        }
    }

    if (!start || !end) {
        printf("Invalid start or end location.\n");
        return;
    }

    double distance = haversine_distance(start->latitude, start->longitude, 
                                         end->latitude, end->longitude);
    printf("Navigating from %s to %s...\n", start_name, end_name);
    printf("Total distance: %.2f kilometers.\n", distance);
}

void print_menu() {
    printf("=== GPS Navigation Options ===\n");
    printf("1. Add Location\n");
    printf("2. Print Locations\n");
    printf("3. Navigate\n");
    printf("4. Exit\n");
}

int main() {
    int choice;
    char name[50];
    double latitude, longitude, start_lat, start_lon, end_lat, end_lon;

    add_location("Home", 40.712776, -74.005974);  // New York
    add_location("Office", 34.052235, -118.243683); // Los Angeles
    add_location("Park", 51.507351, -0.127758);    // London

    while (1) {
        print_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter location name: ");
                scanf("%s", name);
                printf("Enter Latitude: ");
                scanf("%lf", &latitude);
                printf("Enter Longitude: ");
                scanf("%lf", &longitude);
                add_location(name, latitude, longitude);
                break;
            case 2:
                print_locations();
                break;
            case 3:
                printf("Enter start location name: ");
                scanf("%s", name);
                char end_name[50];
                printf("Enter destination location name: ");
                scanf("%s", end_name);
                navigate(name, end_name);
                break;
            case 4:
                printf("Exiting the GPS Navigation Program. Safe travels!\n");
                return 0;
            default:
                printf("Invalid choice, please select again.\n");
        }
    }

    return 0;
}