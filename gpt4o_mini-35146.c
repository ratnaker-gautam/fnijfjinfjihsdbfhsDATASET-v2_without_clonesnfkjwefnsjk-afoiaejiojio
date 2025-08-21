//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define PI 3.14159265358979323846

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void initializeMap(Map* map) {
    map->count = 0;
}

double toRadians(double degree) {
    return degree * (PI / 180.0);
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    lat1 = toRadians(lat1);
    lon1 = toRadians(lon1);
    lat2 = toRadians(lat2);
    lon2 = toRadians(lon2);
    
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    
    double a = pow(sin(dlat / 2), 2) +
               cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    const double R = 6371.0; // Radius of Earth in kilometers
    return R * c; // Distance in kilometers
}

void addLocation(Map* map, const char* name, double latitude, double longitude) {
    if (map->count < MAX_LOCATIONS) {
        strncpy(map->locations[map->count].name, name, 50);
        map->locations[map->count].latitude = latitude;
        map->locations[map->count].longitude = longitude;
        map->count++;
    } else {
        printf("Map is full! Cannot add more locations.\n");
    }
}

Location* findLocation(Map* map, const char* name) {
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->locations[i].name, name) == 0) {
            return &map->locations[i];
        }
    }
    return NULL;
}

void displayMap(Map* map) {
    printf("Current Map Locations:\n");
    for (int i = 0; i < map->count; i++) {
        printf("Location %d: %s (Lat: %.6f, Lon: %.6f)\n",
                i + 1, map->locations[i].name,
                map->locations[i].latitude,
                map->locations[i].longitude);
    }
}

void calculateDistance(Map* map, const char* name1, const char* name2) {
    Location* loc1 = findLocation(map, name1);
    Location* loc2 = findLocation(map, name2);
    
    if (loc1 && loc2) {
        double distance = haversine(loc1->latitude, loc1->longitude,
                                    loc2->latitude, loc2->longitude);
        printf("Distance between %s and %s: %.2f km\n", name1, name2, distance);
    } else {
        printf("One or both locations not found in the map.\n");
    }
}

int main() {
    Map map;
    initializeMap(&map);
    
    printf("Welcome to the Artistic GPS Navigation Simulator!\n");
    
    addLocation(&map, "Eiffel Tower", 48.8584, 2.2941);
    addLocation(&map, "Statue of Liberty", 40.6892, -74.0445);
    addLocation(&map, "Great Wall of China", 40.4319, 116.5704);
    addLocation(&map, "Machu Picchu", -13.1631, -72.5450);
    
    displayMap(&map);
    
    char location1[50], location2[50];
    printf("\nEnter the first location name: ");
    fgets(location1, 50, stdin);
    location1[strcspn(location1, "\n")] = 0; // Remove newline
    
    printf("Enter the second location name: ");
    fgets(location2, 50, stdin);
    location2[strcspn(location2, "\n")] = 0; // Remove newline
    
    calculateDistance(&map, location1, location2);
    
    printf("\nThank you for navigating with us, and have a wonderful journey!\n");
    
    return 0;
}