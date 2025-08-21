//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

void add_location(const char* name, double lat, double lon) {
    if (location_count < MAX_LOCATIONS) {
        strncpy(locations[location_count].name, name, sizeof(locations[location_count].name) - 1);
        locations[location_count].latitude = lat;
        locations[location_count].longitude = lon;
        location_count++;
    } else {
        printf("Location limit reached! Cannot add more locations.\n");
    }
}

double to_radians(double degree) {
    return degree * (M_PI / 180.0);
}

double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
    double d_lat = to_radians(lat2 - lat1);
    double d_lon = to_radians(lon2 - lon1);
    
    double a = sin(d_lat / 2) * sin(d_lat / 2) +
               cos(to_radians(lat1)) * cos(to_radians(lat2)) * 
               sin(d_lon / 2) * sin(d_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return EARTH_RADIUS * c; // in kilometers
}

void find_nearest(Location current_location) {
    double nearest_distance = INFINITY;
    Location nearest_location;

    for (int i = 0; i < location_count; i++) {
        double distance = haversine_distance(current_location.latitude, current_location.longitude,
                                             locations[i].latitude, locations[i].longitude);

        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest_location = locations[i];
        }
    }

    printf("\nThe nearest location is: %s, Distance: %.2f km\n", 
           nearest_location.name, nearest_distance);
}

void print_locations() {
    printf("\nAvailable locations:\n");
    for (int i = 0; i < location_count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", 
               i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

int main() {
    printf("Welcome to the GPS Navigation Simulation!\n\n");

    add_location("Central Park", 40.785091, -73.968285);
    add_location("Statue of Liberty", 40.689247, -74.044502);
    add_location("Empire State Building", 40.748817, -73.985428);
    add_location("Times Square", 40.7580, -73.9855);

    print_locations();

    char current_location_name[50];
    double current_latitude, current_longitude;

    printf("\nPlease enter your current location name: ");
    scanf("%49s", current_location_name);
    
    printf("Enter your current Latitude: ");
    scanf("%lf", &current_latitude);
    
    printf("Enter your current Longitude: ");
    scanf("%lf", &current_longitude);

    Location current_location;
    strncpy(current_location.name, current_location_name, sizeof(current_location.name) - 1);
    current_location.latitude = current_latitude;
    current_location.longitude = current_longitude;

    find_nearest(current_location);

    printf("\nThank you for using the GPS Navigation Simulation!\n");
    return 0;
}