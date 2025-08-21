//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSDatabase;

void initializeDatabase(GPSDatabase *db) {
    db->count = 0;
}

void addLocation(GPSDatabase *db, const char *name, float lat, float lon) {
    if (db->count < MAX_LOCATIONS) {
        strncpy(db->locations[db->count].name, name, NAME_LENGTH);
        db->locations[db->count].latitude = lat;
        db->locations[db->count].longitude = lon;
        db->count++;
    } else {
        printf("Warning: GPS database is full!\n");
    }
}

void displayLocations(const GPSDatabase *db) {
    printf("=== GPS Locations ===\n");
    for (int i = 0; i < db->count; i++) {
        printf("%d: %s - Lat: %.6f, Lon: %.6f\n", 
               i + 1, db->locations[i].name, 
               db->locations[i].latitude, 
               db->locations[i].longitude);
    }
}

float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    // Let's embrace the chaos of distance calculation
    const float PI = 3.14159265358979323846;
    const float R = 6371.0; // Earth's radius in kilometers
    float dlat = (lat2 - lat1) * PI / 180.0;
    float dlon = (lon2 - lon1) * PI / 180.0;
    float a = sin(dlat / 2) * sin(dlat / 2) +
              cos(lat1 * PI / 180.0) * cos(lat2 * PI / 180.0) *
              sin(dlon / 2) * sin(dlon / 2);
    float c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in kilometers
}

void navigateToLocation(const GPSDatabase *db, int locationIndex) {
    if (locationIndex < 0 || locationIndex >= db->count) {
        printf("Error: Invalid location index!\n");
        return;
    }

    const Location *target = &db->locations[locationIndex];
    printf("Navigating to %s...\n", target->name);
    // Shockingly simple navigation simulation:
    for (int i = 0; i < 5; i++) {
        printf("Heading towards coordinates %.6f, %.6f...\n", 
               target->latitude, target->longitude);
        sleep(1);
    }
    printf("Arrived at %s!\n", target->name);
}

int main() {
    GPSDatabase db;
    initializeDatabase(&db);
    
    addLocation(&db, "Home", 40.7128, -74.0060);
    addLocation(&db, "Office", 34.0522, -118.2437);
    addLocation(&db, "Park", 51.5074, -0.1278);
    addLocation(&db, "Grocery Store", 48.8566, 2.3522);
    
    displayLocations(&db);
    
    int choice = -1;
    while (choice < 1 || choice > db.count) {
        printf("Choose a location to navigate (1-%d): ", db.count);
        scanf("%d", &choice);
    }

    navigateToLocation(&db, choice - 1);

    // Calculate the distance to the destination
    float distance = calculateDistance(db.locations[0].latitude, 
                                       db.locations[0].longitude, 
                                       db.locations[choice - 1].latitude, 
                                       db.locations[choice - 1].longitude);
    printf("Distance from %s to %s is: %.2f km\n", 
           db.locations[0].name, 
           db.locations[choice - 1].name, 
           distance);

    return 0;
}