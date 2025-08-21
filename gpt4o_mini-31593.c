//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationList;

void init_location_list(LocationList *list) {
    list->count = 0;
}

void add_location(LocationList *list, const char *name, float latitude, float longitude) {
    if (list->count < MAX_LOCATIONS) {
        strncpy(list->locations[list->count].name, name, MAX_NAME_LENGTH - 1);
        list->locations[list->count].latitude = latitude;
        list->locations[list->count].longitude = longitude;
        list->count++;
    } else {
        printf("Location list is full! Cannot add more locations.\n");
    }
}

void print_locations(const LocationList *list) {
    printf("Locations:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, list->locations[i].name, list->locations[i].latitude, list->locations[i].longitude);
    }
}

float calculate_distance(float lat1, float lon1, float lat2, float lon2) {
    const float R = 6371.0; // Earth's radius in kilometers
    float dlat = (lat2 - lat1) * (3.14159265358979323846 / 180.0);
    float dlon = (lon2 - lon1) * (3.14159265358979323846 / 180.0);
    
    float a = sin(dlat / 2) * sin(dlat / 2) +
              cos(lat1 * (3.14159265358979323846 / 180.0)) * cos(lat2 * (3.14159265358979323846 / 180.0)) *
              sin(dlon / 2) * sin(dlon / 2);
    float c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c;
}

void find_nearest_location(const LocationList *list, float current_lat, float current_lon) {
    if (list->count == 0) {
        printf("No locations available to find nearest location.\n");
        return;
    }

    int nearest_index = 0;
    float nearest_distance = calculate_distance(current_lat, current_lon, list->locations[0].latitude, list->locations[0].longitude);

    for (int i = 1; i < list->count; i++) {
        float distance = calculate_distance(current_lat, current_lon, list->locations[i].latitude, list->locations[i].longitude);
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest_index = i;
        }
    }

    printf("Nearest location is %s at a distance of %.2f km.\n", list->locations[nearest_index].name, nearest_distance);
}

int main() {
    LocationList myLocations;
    init_location_list(&myLocations);

    add_location(&myLocations, "Location A", 40.748817, -73.985428); // New York City
    add_location(&myLocations, "Location B", 34.052235, -118.243683); // Los Angeles
    add_location(&myLocations, "Location C", 51.507351, -0.127758); // London
    add_location(&myLocations, "Location D", -33.865143, 151.209900); // Sydney

    print_locations(&myLocations);

    float current_latitude = 34.0522;  // Current position
    float current_longitude = -118.2437; // Current position

    find_nearest_location(&myLocations, current_latitude, current_longitude);

    return 0;
}