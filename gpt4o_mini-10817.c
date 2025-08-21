//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h> // for sleep function

#define MAX_NAME_LENGTH 100
#define MAX_LOCATIONS 10
#define EARTH_RADIUS 6371.0 // in kilometers

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

void addLocation(const char *name, double latitude, double longitude) {
    if (location_count < MAX_LOCATIONS) {
        strncpy(locations[location_count].name, name, MAX_NAME_LENGTH - 1);
        locations[location_count].latitude = latitude;
        locations[location_count].longitude = longitude;
        location_count++;
    } else {
        printf("Location list is full!\n");
    }
}

double toRadians(double degree) {
    return degree * (M_PI / 180.0);
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = toRadians(lat2 - lat1);
    double dlon = toRadians(lon2 - lon1);
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(toRadians(lat1)) * cos(toRadians(lat2)) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void displayInstructions(const Location *start, const Location *end) {
    printf("Starting from: %s (Lat: %.6f, Lon: %.6f)\n", start->name, start->latitude, start->longitude);
    printf("Heading to: %s (Lat: %.6f, Lon: %.6f)\n", end->name, end->latitude, end->longitude);
    double distance = calculateDistance(start->latitude, start->longitude, end->latitude, end->longitude);
    printf("Total distance to destination: %.2f km\n", distance);
}

void navigate(const Location *start, const Location *end) {
    double distance = calculateDistance(start->latitude, start->longitude, end->latitude, end->longitude);
    double step_distance = distance / 10; // Simulate in 10 steps
    for (int i = 1; i <= 10; i++) {
        double current_lat = start->latitude + (end->latitude - start->latitude) * (i / 10.0);
        double current_lon = start->longitude + (end->longitude - start->longitude) * (i / 10.0);
        printf("Moving to: %.6f, %.6f at step %d\n", current_lat, current_lon, i);
        sleep(1); // Simulate time delay
    }
    printf("You have reached your destination: %s!\n", end->name);
}

int main() {
    addLocation("Home", 40.7128, -74.0060);     // New York City
    addLocation("Office", 34.0522, -118.2437);   // Los Angeles
    addLocation("Park", 51.5074, -0.1278);        // London
    addLocation("Mall", 35.6895, 139.6917);       // Tokyo
    
    char start_name[MAX_NAME_LENGTH], end_name[MAX_NAME_LENGTH];
    
    printf("Enter the starting location name: ");
    fgets(start_name, MAX_NAME_LENGTH, stdin);
    start_name[strcspn(start_name, "\n")] = 0; // Remove newline
    
    printf("Enter the destination location name: ");
    fgets(end_name, MAX_NAME_LENGTH, stdin);
    end_name[strcspn(end_name, "\n")] = 0; // Remove newline
    
    Location *start = NULL;
    Location *end = NULL;
    
    for (int i = 0; i < location_count; i++) {
        if (strcmp(start_name, locations[i].name) == 0) {
            start = &locations[i];
        }
        if (strcmp(end_name, locations[i].name) == 0) {
            end = &locations[i];
        }
    }
    
    if (start && end) {
        displayInstructions(start, end);
        navigate(start, end);
    } else {
        printf("One or both locations not found!\n");
    }
    
    return 0;
}