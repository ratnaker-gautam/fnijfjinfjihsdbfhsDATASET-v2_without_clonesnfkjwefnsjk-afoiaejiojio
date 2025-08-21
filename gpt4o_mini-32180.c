//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define NAME_SIZE 30

typedef struct {
    char name[NAME_SIZE];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationMap;

void addLocation(LocationMap *map, const char *name, double latitude, double longitude) {
    if (map->count < MAX_LOCATIONS) {
        strncpy(map->locations[map->count].name, name, NAME_SIZE);
        map->locations[map->count].latitude = latitude;
        map->locations[map->count].longitude = longitude;
        map->count++;
    } else {
        printf("Location Map Full! Cannot add more locations.\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of Earth in kilometers
    double lat_diff = (lat2 - lat1) * M_PI / 180.0;
    double lon_diff = (lon2 - lon1) * M_PI / 180.0;

    double a = sin(lat_diff / 2) * sin(lat_diff / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(lon_diff / 2) * sin(lon_diff / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c;
}

void displayLocationMap(const LocationMap *map) {
    printf("Location Map:\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, map->locations[i].name, 
               map->locations[i].latitude, map->locations[i].longitude);
    }
}

void navigate(const LocationMap *map) {
    if (map->count < 2) {
        printf("Need at least 2 locations to navigate.\n");
        return;
    }

    int start, end;
    printf("Select starting location (1 to %d): ", map->count);
    scanf("%d", &start);
    printf("Select destination location (1 to %d): ", map->count);
    scanf("%d", &end);

    if (start < 1 || start > map->count || end < 1 || end > map->count) {
        printf("Invalid selection. Please select valid locations.\n");
        return;
    }

    double distance = calculateDistance(map->locations[start - 1].latitude, 
                                        map->locations[start - 1].longitude,
                                        map->locations[end - 1].latitude, 
                                        map->locations[end - 1].longitude);
    
    printf("Navigating from %s to %s...\n", map->locations[start - 1].name, map->locations[end - 1].name);
    printf("Distance: %.2f km\n", distance);
    printf("Estimated travel time: %.2f hours at 60 km/h\n", distance / 60.0);
}

int main() {
    LocationMap map;
    map.count = 0;

    addLocation(&map, "City Park", 40.748817, -73.985428);
    addLocation(&map, "Library", 40.748944, -73.981155);
    addLocation(&map, "Coffee Shop", 40.742054, -73.988151);
    addLocation(&map, "Museum", 40.779437, -73.963244);
    addLocation(&map, "Train Station", 40.754932, -73.984016);

    int choice;
    
    do {
        printf("\nGPS Navigation Simulation\n");
        printf("1. Display Locations\n");
        printf("2. Navigate\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayLocationMap(&map);
                break;
            case 2:
                navigate(&map);
                break;
            case 3:
                printf("Exiting GPS Navigation Simulation. Safe travels!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}