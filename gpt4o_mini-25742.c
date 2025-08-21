//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: unmistakable
#include <stdio.h>
#include <math.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define EARTH_RADIUS 6371.0 // Radius of the Earth in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

// Function to add a location
void add_location(const char* name, double latitude, double longitude) {
    if (location_count < MAX_LOCATIONS) {
        strcpy(locations[location_count].name, name);
        locations[location_count].latitude = latitude;
        locations[location_count].longitude = longitude;
        location_count++;
    } else {
        printf("Location list is full!\n");
    }
}

// Function to calculate the distance between two points
double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2.0) * sin(dlat / 2.0) +
               cos(lat1) * cos(lat2) * sin(dlon / 2.0) * sin(dlon / 2.0);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c; // Distance in kilometers
}

// Function to get a location by name
int get_location_index(const char* name) {
    for (int i = 0; i < location_count; i++) {
        if (strcmp(locations[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

// Function to display directions from one location to another
void display_directions(const char* start_name, const char* end_name) {
    int start_idx = get_location_index(start_name);
    int end_idx = get_location_index(end_name);
    
    if (start_idx == -1) {
        printf("Start location not found!\n");
        return;
    }
    if (end_idx == -1) {
        printf("End location not found!\n");
        return;
    }

    double distance = calculate_distance(
        locations[start_idx].latitude, locations[start_idx].longitude,
        locations[end_idx].latitude, locations[end_idx].longitude
    );

    printf("Directions from %s to %s:\n", start_name, end_name);
    printf("Distance: %.2f km\n", distance);
    printf("Please head in the general direction of %s from %s depending on current traffic conditions.\n",
           end_name, start_name);
}

int main() {
    // Adding some sample locations
    add_location("Home", 40.7128, -74.0060); // New York City
    add_location("Office", 40.7580, -73.9855); // Times Square
    add_location("Central Park", 40.7851, -73.9683); // Central Park
    add_location("Statue of Liberty", 40.6892, -74.0445); // Statue of Liberty

    char start[50];
    char end[50];

    printf("GPS Navigation Simulation\n");
    printf("---------------------------\n");
    printf("Available locations:\n");
    for (int i = 0; i < location_count; i++) {
        printf("- %s\n", locations[i].name);
    }

    printf("Enter your current location: ");
    fgets(start, sizeof(start), stdin);
    start[strcspn(start, "\n")] = 0; // Remove newline character

    printf("Enter your destination: ");
    fgets(end, sizeof(end), stdin);
    end[strcspn(end, "\n")] = 0; // Remove newline character

    display_directions(start, end);

    return 0;
}