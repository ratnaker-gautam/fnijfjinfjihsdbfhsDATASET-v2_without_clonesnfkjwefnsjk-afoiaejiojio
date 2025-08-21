//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0 // Earth's radius in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

void add_location(const char* name, double latitude, double longitude) {
    if (location_count < MAX_LOCATIONS) {
        strncpy(locations[location_count].name, name, 50);
        locations[location_count].latitude = latitude;
        locations[location_count].longitude = longitude;
        location_count++;
    } else {
        printf("Location limit reached!\n");
    }
}

double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = (lat2 - lat1) * (M_PI / 180.0);
    double dlon = (lon2 - lon1) * (M_PI / 180.0);
    
    lat1 = lat1 * (M_PI / 180.0);
    lat2 = lat2 * (M_PI / 180.0);

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) * 
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

void find_nearest_location(double current_lat, double current_lon) {
    double min_distance = -1;
    char nearest_location[50];

    for (int i = 0; i < location_count; i++) {
        double distance = haversine_distance(current_lat, current_lon, locations[i].latitude, locations[i].longitude);
        if (min_distance < 0 || distance < min_distance) {
            min_distance = distance;
            strncpy(nearest_location, locations[i].name, 50);
        }
    }

    if (min_distance >= 0) {
        printf("The nearest location is: %s, Distance: %.2f km\n", nearest_location, min_distance);
    } else {
        printf("No locations available.\n");
    }
}

void display_locations() {
    printf("Available Locations:\n");
    for (int i = 0; i < location_count; i++) {
        printf(" %s: [%f, %f]\n", locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

int main() {
    add_location("Home", 37.7749, -122.4194); // San Francisco
    add_location("Office", 40.7128, -74.0060); // New York
    add_location("Park", 34.0522, -118.2437); // Los Angeles
    add_location("Library", 51.5074, -0.1278); // London
    add_location("Museum", 48.8566, 2.3522);  // Paris

    display_locations();
    
    double current_lat = 37.7749; // Current lat long for testing
    double current_lon = -122.4194;

    printf("Current position: [%f, %f]\n", current_lat, current_lon);
    find_nearest_location(current_lat, current_lon);

    printf("\nPress Enter to exit...\n");
    getchar(); // Wait for user to acknowledge before exit
    return 0;
}