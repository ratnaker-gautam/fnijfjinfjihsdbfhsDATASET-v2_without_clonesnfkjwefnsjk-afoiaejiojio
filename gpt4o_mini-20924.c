//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define NAME_LENGTH 50
#define EARTH_RADIUS 6371.0  // Radius of Earth in kilometers

typedef struct {
    char name[NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

void add_location(const char *name, double latitude, double longitude) {
    if (location_count < MAX_LOCATIONS) {
        strncpy(locations[location_count].name, name, NAME_LENGTH);
        locations[location_count].latitude = latitude;
        locations[location_count].longitude = longitude;
        location_count++;
    } else {
        printf("Location limit reached. Cannot add more locations.\n");
    }
}

double to_radians(double degree) {
    return degree * M_PI / 180.0;
}

double distance_between(double lat1, double lon1, double lat2, double lon2) {
    double dlat = to_radians(lat2 - lat1);
    double dlon = to_radians(lon2 - lon1);
    
    lat1 = to_radians(lat1);
    lat2 = to_radians(lat2);

    double a = sin(dlat/2) * sin(dlat/2) +
               cos(lat1) * cos(lat2) *
               sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    double distance = EARTH_RADIUS * c;
    
    return distance;
}

void find_nearest_location(double user_latitude, double user_longitude) {
    double min_distance = INFINITY;
    int nearest_index = -1;

    for (int i = 0; i < location_count; i++) {
        double dist = distance_between(user_latitude, user_longitude, 
                                        locations[i].latitude, 
                                        locations[i].longitude);
        if (dist < min_distance) {
            min_distance = dist;
            nearest_index = i;
        }
    }

    if (nearest_index >= 0) {
        printf("Nearest Location: %s, Distance: %.2f km\n", 
               locations[nearest_index].name, min_distance);
    } else {
        printf("No locations available to compare.\n");
    }
}

void display_locations() {
    printf("Locations:\n");
    for (int i = 0; i < location_count; i++) {
        printf("%d: %s (Lat: %.4f, Lon: %.4f)\n", 
               i + 1, locations[i].name, 
               locations[i].latitude, 
               locations[i].longitude);
    }
}

int main() {
    printf("Welcome to GPS Navigation Simulation!\n");

    add_location("Home", 37.7749, -122.4194); // San Francisco
    add_location("Work", 34.0522, -118.2437); // Los Angeles
    add_location("Park", 40.7128, -74.0060);  // New York

    display_locations();

    double user_latitude, user_longitude;
    printf("Enter your current latitude: ");
    scanf("%lf", &user_latitude);
    printf("Enter your current longitude: ");
    scanf("%lf", &user_longitude);

    find_nearest_location(user_latitude, user_longitude);

    printf("Thank you for using the GPS Navigation Simulation!\n");
    return 0;
}