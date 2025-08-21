//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigationSystem;

double degrees_to_radians(double degrees) {
    return degrees * M_PI / 180.0;
}

double calculate_distance(Location loc1, Location loc2) {
    double lat1_rad = degrees_to_radians(loc1.latitude);
    double lat2_rad = degrees_to_radians(loc2.latitude);
    double lon1_rad = degrees_to_radians(loc1.longitude);
    double lon2_rad = degrees_to_radians(loc2.longitude);

    double dlat = lat2_rad - lat1_rad;
    double dlon = lon2_rad - lon1_rad;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1_rad) * cos(lat2_rad) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    const double EARTH_RADIUS = 6371.0; // Earth's radius in kilometers
    return EARTH_RADIUS * c;
}

void initialize_gps_navigation_system(GPSNavigationSystem *gps) {
    gps->count = 0;
}

void add_location(GPSNavigationSystem *gps, const char *name, double latitude, double longitude) {
    if (gps->count < MAX_LOCATIONS) {
        strncpy(gps->locations[gps->count].name, name, MAX_NAME_LENGTH);
        gps->locations[gps->count].latitude = latitude;
        gps->locations[gps->count].longitude = longitude;
        gps->count++;
    } else {
        printf("Cannot add more locations, maximum reached.\n");
    }
}

void display_locations(GPSNavigationSystem gps) {
    printf("Locations in the GPS Navigation System:\n");
    for (int i = 0; i < gps.count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, gps.locations[i].name, gps.locations[i].latitude, gps.locations[i].longitude);
    }
}

void navigate(GPSNavigationSystem gps, const char *start_location_name, const char *end_location_name) {
    Location start_location;
    Location end_location;
    int start_found = 0, end_found = 0;

    for (int i = 0; i < gps.count; i++) {
        if (strcmp(gps.locations[i].name, start_location_name) == 0) {
            start_location = gps.locations[i];
            start_found = 1;
        }
        if (strcmp(gps.locations[i].name, end_location_name) == 0) {
            end_location = gps.locations[i];
            end_found = 1;
        }
        if (start_found && end_found) break;
    }

    if (start_found && end_found) {
        double distance = calculate_distance(start_location, end_location);
        printf("Navigating from %s to %s.\nDistance: %.2f km\n", start_location.name, end_location.name, distance);
    } else {
        if (!start_found) {
            printf("Start location '%s' not found.\n", start_location_name);
        }
        if (!end_found) {
            printf("End location '%s' not found.\n", end_location_name);
        }
    }
}

int main() {
    GPSNavigationSystem gps;
    initialize_gps_navigation_system(&gps);

    add_location(&gps, "Home", 40.712776, -74.005974);
    add_location(&gps, "Office", 34.052235, -118.243683);
    add_location(&gps, "Park", 37.774929, -122.419418);
    add_location(&gps, "Library", 51.507351, -0.127758);
    
    display_locations(gps);
    
    printf("\nStarting navigation...\n");
    navigate(gps, "Home", "Office");
    navigate(gps, "Park", "Library");
    navigate(gps, "Home", "Unknown Place");

    return 0;
}