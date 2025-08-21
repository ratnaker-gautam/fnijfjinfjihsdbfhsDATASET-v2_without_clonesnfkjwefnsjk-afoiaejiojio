//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 10

typedef struct {
    char name[50];
    double latitude;  // in degrees
    double longitude; // in degrees
} Location;

Location locations[MAX_LOCATIONS];
int location_count = 0;

// Function to add a location
void add_location(const char* name, double latitude, double longitude) {
    if (location_count < MAX_LOCATIONS) {
        strncpy(locations[location_count].name, name, 49);
        locations[location_count].latitude = latitude;
        locations[location_count].longitude = longitude;
        location_count++;
    } else {
        printf("Location list is full!\n");
    }
}

// Function to calculate distance between two locations
double calculate_distance(Location a, Location b) {
    const double EARTH_RADIUS = 6371.0; // in kilometers
    double lat_diff = (b.latitude - a.latitude) * (M_PI / 180.0);
    double lon_diff = (b.longitude - a.longitude) * (M_PI / 180.0);

    double a1 = sin(lat_diff / 2) * sin(lat_diff / 2) + 
                cos(a.latitude * (M_PI / 180.0)) * cos(b.latitude * (M_PI / 180.0)) * 
                sin(lon_diff / 2) * sin(lon_diff / 2);
    double c = 2 * atan2(sqrt(a1), sqrt(1 - a1));

    return EARTH_RADIUS * c; // in kilometers
}

// Function to display available locations
void display_locations() {
    printf("Available Locations:\n");
    for (int i = 0; i < location_count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

// Function to navigate from one location to another
void navigate(int start_index, int end_index) {
    if (start_index < 0 || end_index < 0 || 
        start_index >= location_count || end_index >= location_count) {
        printf("Invalid location index!\n");
        return;
    }

    Location start = locations[start_index];
    Location end = locations[end_index];

    double distance = calculate_distance(start, end);
    printf("Navigating from %s to %s...\n", start.name, end.name);
    printf("Distance: %.2f km\n", distance);
}

int main() {
    // Adding some predefined locations
    add_location("Home", 40.712776, -74.005974);    // New York City
    add_location("Office", 34.052235, -118.243683);  // Los Angeles
    add_location("Airport", 51.470020, -0.454295);   // Heathrow Airport
    add_location("Museum", 48.861992, 2.331498);     // Louvre Museum
    add_location("Park", 41.785610, -87.600609);     // Millennium Park

    int start, end;
    while (1) {
        display_locations();
        printf("Enter the starting location index (0 to exit): ");
        scanf("%d", &start);
        if (start == 0) break; // Exit

        printf("Enter the destination location index: ");
        scanf("%d", &end);

        navigate(start - 1, end - 1); // Adjust for 0 indexing
    }

    printf("Thank you for using the GPS Navigation Simulation!\n");
    return 0;
}