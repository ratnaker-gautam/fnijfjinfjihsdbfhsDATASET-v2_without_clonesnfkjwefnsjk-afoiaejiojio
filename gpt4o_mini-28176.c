//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define LOCATION_NAME_LENGTH 50

typedef struct {
    char name[LOCATION_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationDatabase;

// Function to initialize the database
void initDatabase(LocationDatabase* db) {
    db->count = 0;
}

// Function to add a location to the database
int addLocation(LocationDatabase* db, const char* name, float latitude, float longitude) {
    if(db->count >= MAX_LOCATIONS) {
        fprintf(stderr, "Error: Database is full.\n");
        return -1;
    }
    strncpy(db->locations[db->count].name, name, LOCATION_NAME_LENGTH - 1);
    db->locations[db->count].name[LOCATION_NAME_LENGTH - 1] = '\0'; // Null-terminate
    db->locations[db->count].latitude = latitude;
    db->locations[db->count].longitude = longitude;
    db->count++;
    return 0;
}

// Function to find a location in the database
Location* findLocation(LocationDatabase* db, const char* name) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->locations[i].name, name) == 0) {
            return &db->locations[i];
        }
    }
    return NULL; // Not found
}

// Function to calculate the distance between two coordinates (Haversine formula)
double haversine(float lat1, float lon1, float lat2, float lon2) {
    const double R = 6371.0; // Radius of the Earth in kilometers
    double dLat = (lat2 - lat1) * (3.14159265358979323846 / 180);
    double dLon = (lon2 - lon1) * (3.14159265358979323846 / 180);
    double a = sin(dLat/2) * sin(dLat/2) + cos(lat1 * (3.14159265358979323846 / 180))
               * cos(lat2 * (3.14159265358979323846 / 180)) * sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return R * c; // Distance in kilometers
}

// Function to display directions (basic placeholder)
void displayDirections(Location* start, Location* end) {
    printf("Start from %s (Lat: %.6f, Lon: %.6f)\n", start->name, start->latitude, start->longitude);
    printf("Go to %s (Lat: %.6f, Lon: %.6f)\n", end->name, end->latitude, end->longitude);
    double distance = haversine(start->latitude, start->longitude, end->latitude, end->longitude);
    printf("Total distance is: %.2f km\n", distance);
}

int main() {
    LocationDatabase db;
    initDatabase(&db);

    // Adding example locations to the database
    addLocation(&db, "Home", 37.7749, -122.4194); // San Francisco
    addLocation(&db, "Office", 34.0522, -118.2437); // Los Angeles
    addLocation(&db, "Park", 36.7783, -119.4179); // California

    char startName[LOCATION_NAME_LENGTH];
    char endName[LOCATION_NAME_LENGTH];

    printf("Enter your starting location: ");
    fgets(startName, sizeof(startName), stdin);
    startName[strcspn(startName, "\n")] = 0; // Remove newline

    printf("Enter your destination location: ");
    fgets(endName, sizeof(endName), stdin);
    endName[strcspn(endName, "\n")] = 0; // Remove newline

    Location* startLocation = findLocation(&db, startName);
    Location* endLocation = findLocation(&db, endName);

    if (startLocation && endLocation) {
        displayDirections(startLocation, endLocation);
    } else {
        if (!startLocation) {
            printf("Starting location '%s' not found.\n", startName);
        }
        if (!endLocation) {
            printf("Destination '%s' not found.\n", endName);
        }
    }

    return 0;
}