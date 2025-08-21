//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
} LocationList;

// Function Prototypes
void addLocation(LocationList* list, const char* name, double latitude, double longitude);
void displayLocations(const LocationList* list);
void calculateDistance(double lat1, double lon1, double lat2, double lon2, char* result);
void navigateTo(const LocationList* list, const char* destination);

int main() {
    LocationList myLocations = { .count = 0 };
    
    addLocation(&myLocations, "Home", 37.7749, -122.4194);
    addLocation(&myLocations, "Work", 37.3382, -121.8863);
    addLocation(&myLocations, "Park", 37.7694, -122.4862);
    
    displayLocations(&myLocations);
    
    char destination[MAX_NAME_LENGTH];
    printf("\nEnter the name of the location to navigate to: ");
    fgets(destination, MAX_NAME_LENGTH, stdin);
    destination[strcspn(destination, "\n")] = 0; // Remove newline character

    navigateTo(&myLocations, destination);
    
    return 0;
}

void addLocation(LocationList* list, const char* name, double latitude, double longitude) {
    if (list->count < MAX_LOCATIONS) {
        strncpy(list->locations[list->count].name, name, MAX_NAME_LENGTH);
        list->locations[list->count].latitude = latitude;
        list->locations[list->count].longitude = longitude;
        list->count++;
    } else {
        printf("Location list is full, cannot add more locations.\n");
    }
}

void displayLocations(const LocationList* list) {
    printf("\nAvailable Locations:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s (Lat: %.4f, Lon: %.4f)\n",
               i + 1,
               list->locations[i].name,
               list->locations[i].latitude,
               list->locations[i].longitude);
    }
}

void calculateDistance(double lat1, double lon1, double lat2, double lon2, char* result) {
    const double R = 6371.0; // Earth's radius in kilometers
    double dLat = (lat2 - lat1) * (3.14159 / 180.0);
    double dLon = (lon2 - lon1) * (3.14159 / 180.0);
    
    lat1 = lat1 * (3.14159 / 180.0);
    lat2 = lat2 * (3.14159 / 180.0);
    
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = R * c;
    
    sprintf(result, "The distance is %.2f km", distance);
}

void navigateTo(const LocationList* list, const char* destination) {
    double homeLat = 37.7749;
    double homeLon = -122.4194;
    
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->locations[i].name, destination) == 0) {
            char result[100] = {0};
            calculateDistance(homeLat, homeLon, list->locations[i].latitude, list->locations[i].longitude, result);
            printf("%s\n", result);
            return;
        }
    }
    
    printf("Location '%s' not found.\n", destination);
}