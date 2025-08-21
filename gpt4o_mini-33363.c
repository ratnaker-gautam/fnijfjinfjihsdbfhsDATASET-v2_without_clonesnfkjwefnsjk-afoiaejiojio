//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define EARTH_RADIUS 6371.0 // Earth's radius in kilometers
#define MAX_LOCATIONS 100

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

void add_location(const char *name, double latitude, double longitude) {
    if (location_count >= MAX_LOCATIONS) {
        printf("Location database full!\n");
        return;
    }
    strcpy(locations[location_count].name, name);
    locations[location_count].latitude = latitude;
    locations[location_count].longitude = longitude;
    location_count++;
}

double deg_to_rad(double degree) {
    return degree * (M_PI / 180);
}

double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = deg_to_rad(lat2 - lat1);
    double dlon = deg_to_rad(lon2 - lon1);

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(deg_to_rad(lat1)) * cos(deg_to_rad(lat2)) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c; // Distance in kilometers
}

void find_distance(const char *start_name, const char *end_name) {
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

    if (start == NULL || end == NULL) {
        printf("Error: One or both locations not found.\n");
        return;
    }

    double distance = haversine_distance(start->latitude, start->longitude,
                                         end->latitude, end->longitude);
    printf("Distance from %s to %s: %.2f km\n", start->name, end->name, distance);
}

void display_locations() {
    printf("Available Locations:\n");
    for (int i = 0; i < location_count; i++) {
        printf("%s: (%.6f, %.6f)\n", locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

int main() {
    // Add some locations
    add_location("New York", 40.712776, -74.005974);
    add_location("Los Angeles", 34.052235, -118.243683);
    add_location("Chicago", 41.878113, -87.629799);
    add_location("Houston", 29.760427, -95.369804);
    add_location("Miami", 25.7617, -80.1918);
    
    while (1) {
        printf("\nGPS Navigation Simulation\n");
        printf("1. Display Locations\n");
        printf("2. Calculate Distance\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        
        int choice;
        scanf("%d", &choice);
        
        if (choice == 1) {
            display_locations();
        } else if (choice == 2) {
            char start[50], end[50];
            printf("Enter start location name: ");
            scanf("%s", start);
            printf("Enter end location name: ");
            scanf("%s", end);
            find_distance(start, end);
        } else if (choice == 3) {
            printf("Exiting the program.\n");
            break;
        } else {
            printf("Invalid choice. Please select a valid option.\n");
        }
    }
    
    return 0;
}