//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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
} Map;

double degrees_to_radians(double degrees) {
    return degrees * (M_PI / 180.0);
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dlat = degrees_to_radians(lat2 - lat1);
    double dlon = degrees_to_radians(lon2 - lon1);

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(degrees_to_radians(lat1)) * cos(degrees_to_radians(lat2)) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double radius_of_earth = 6371; // Earth's radius in kilometers
    return radius_of_earth * c;
}

void add_location(Map *map, const char *name, double latitude, double longitude) {
    if (map->count < MAX_LOCATIONS) {
        strcpy(map->locations[map->count].name, name);
        map->locations[map->count].latitude = latitude;
        map->locations[map->count].longitude = longitude;
        map->count++;
    } else {
        printf("Max locations reached. Unable to add %s.\n", name);
    }
}

void display_locations(Map *map) {
    printf("Available Locations:\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1,
               map->locations[i].name,
               map->locations[i].latitude,
               map->locations[i].longitude);
    }
}

void find_nearest_location(Map *map, double latitude, double longitude) {
    double min_distance = -1;
    int nearest_index = -1;

    for (int i = 0; i < map->count; i++) {
        double distance = haversine(latitude, longitude,
                                     map->locations[i].latitude,
                                     map->locations[i].longitude);
        if (min_distance == -1 || distance < min_distance) {
            min_distance = distance;
            nearest_index = i;
        }
    }

    if (nearest_index != -1) {
        printf("Nearest location: %s (Distance: %.2f km)\n",
               map->locations[nearest_index].name, min_distance);
    } else {
        printf("No locations available.\n");
    }
}

int main() {
    Map city_map;
    city_map.count = 0;

    add_location(&city_map, "Library", 40.730610, -73.935242);
    add_location(&city_map, "Coffee Shop", 40.741895, -73.989308);
    add_location(&city_map, "Museum", 40.779437, -73.963244);
    add_location(&city_map, "Park", 40.785091, -73.968285);
    
    char command[MAX_NAME_LENGTH];
    double user_latitude, user_longitude;

    while (1) {
        printf("\nEnter your current location (Lat Lon) or type 'EXIT' to quit: ");
        if (scanf("%s", command) && strcmp(command, "EXIT") == 0) {
            break;
        }
        ungetc(command[0], stdin); // Push back for a potential double read
        scanf("%lf %lf", &user_latitude, &user_longitude);

        display_locations(&city_map);
        find_nearest_location(&city_map, user_latitude, user_longitude);
    }
    
    printf("Exiting GPS Navigation Simulation. Safe travels!\n");
    return 0;
}