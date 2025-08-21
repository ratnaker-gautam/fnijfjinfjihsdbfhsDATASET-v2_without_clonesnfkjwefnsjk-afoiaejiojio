//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371 // Radius of Earth in kilometers

typedef struct {
    char name[100];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationList;

void add_location(LocationList *list, const char *name, double latitude, double longitude) {
    if (list->count < MAX_LOCATIONS) {
        strncpy(list->locations[list->count].name, name, 100);
        list->locations[list->count].latitude = latitude;
        list->locations[list->count].longitude = longitude;
        list->count++;
    } else {
        printf("Location list is full!\n");
    }
}

double to_radians(double degree) {
    return degree * M_PI / 180.0;
}

double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = to_radians(lat2 - lat1);
    double dlon = to_radians(lon2 - lon1);
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(to_radians(lat1)) * cos(to_radians(lat2)) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c; // Distance in kilometers
}

void find_nearest_location(LocationList *list, double user_lat, double user_lon) {
    double min_distance = INFINITY;
    int nearest_index = -1;

    for (int i = 0; i < list->count; i++) {
        double distance = haversine_distance(user_lat, user_lon, list->locations[i].latitude, list->locations[i].longitude);
        if (distance < min_distance) {
            min_distance = distance;
            nearest_index = i;
        }
    }

    if (nearest_index != -1) {
        printf("Nearest location: %s\n", list->locations[nearest_index].name);
        printf("Distance: %.2f km\n", min_distance);
    } else {
        printf("No locations available.\n");
    }
}

void display_locations(const LocationList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("Location %d: %s | Latitude: %.5f | Longitude: %.5f\n",
               i + 1,
               list->locations[i].name,
               list->locations[i].latitude,
               list->locations[i].longitude);
    }
}

int main() {
    LocationList location_list;
    location_list.count = 0;

    add_location(&location_list, "Eiffel Tower", 48.8588443, 2.2943506);
    add_location(&location_list, "Statue of Liberty", 40.6892494, -74.0445004);
    add_location(&location_list, "Great Wall of China", 40.4319077, 116.5703749);
    add_location(&location_list, "Machu Picchu", -13.163068, -72.545128);
    add_location(&location_list, "Sydney Opera House", -33.8567844, 151.2152967);

    printf("All Locations:\n");
    display_locations(&location_list);

    double user_latitude = 37.7749; // Example user location (San Francisco)
    double user_longitude = -122.4194;

    printf("\nUser Location: Latitude: %.5f, Longitude: %.5f\n", user_latitude, user_longitude);
    find_nearest_location(&location_list, user_latitude, user_longitude);

    return 0;
}