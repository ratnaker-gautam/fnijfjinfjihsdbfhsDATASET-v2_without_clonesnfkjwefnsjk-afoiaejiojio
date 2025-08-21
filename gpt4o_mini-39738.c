//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50

typedef struct Location {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct GPSNavigation {
    Location locations[MAX_LOCATIONS];
    int total_locations;
} GPSNavigation;

void initialize_navigation(GPSNavigation* gps) {
    gps->total_locations = 0;
}

int add_location(GPSNavigation* gps, const char* name, float latitude, float longitude) {
    if (gps->total_locations >= MAX_LOCATIONS) {
        return -1; // Unable to add location, limit reached
    }

    strncpy(gps->locations[gps->total_locations].name, name, MAX_NAME_LENGTH);
    gps->locations[gps->total_locations].latitude = latitude;
    gps->locations[gps->total_locations].longitude = longitude;
    gps->total_locations++;
    
    return 0; // Success
}

void display_locations(GPSNavigation* gps) {
    printf("Saved Locations:\n");
    for (int i = 0; i < gps->total_locations; i++) {
        printf("%d. %s - (%.6f, %.6f)\n", i + 1, gps->locations[i].name, 
                gps->locations[i].latitude, gps->locations[i].longitude);
    }
}

float calculate_distance(float lat1, float lon1, float lat2, float lon2) {
    const float R = 6371.0; // Radius of Earth in kilometers
    float dlat = (lat2 - lat1) * (3.141592653589793 / 180.0); // Convert to radians
    float dlon = (lon2 - lon1) * (3.141592653589793 / 180.0);
    
    float a = sin(dlat / 2) * sin(dlat / 2) +
              cos(lat1 * (3.141592653589793 / 180.0)) * cos(lat2 * (3.141592653589793 / 180.0)) *
              sin(dlon / 2) * sin(dlon / 2);
    float c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c; // Distance in kilometers
}

void find_nearest_location(GPSNavigation* gps, float current_lat, float current_lon) {
    if (gps->total_locations == 0) {
        printf("No locations saved.\n");
        return;
    }

    Location nearest_location;
    float nearest_distance = __FLT_MAX__; // Start with a large number
    for (int i = 0; i < gps->total_locations; i++) {
        float distance = calculate_distance(current_lat, current_lon, 
                                      gps->locations[i].latitude, 
                                      gps->locations[i].longitude);
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest_location = gps->locations[i];
        }
    }

    printf("Nearest Location: %s at a distance of %.2f km\n", 
            nearest_location.name, nearest_distance);
}

int main() {
    GPSNavigation gps;
    initialize_navigation(&gps);
    
    add_location(&gps, "Home", 12.9716, 77.5946); // Bangalore coordinates
    add_location(&gps, "Office", 12.9352, 77.6259); // Another Bangalore point
    add_location(&gps, "Park", 12.9260, 77.6762); // Another point
    
    display_locations(&gps);
    
    float current_latitude = 12.9352; // Current location latitude
    float current_longitude = 77.6259; // Current location longitude
    
    find_nearest_location(&gps, current_latitude, current_longitude);
    
    return 0;
}