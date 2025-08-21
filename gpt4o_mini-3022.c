//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0 // Earth's radius in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int num_locations = 0;

void add_location(const char* name, double latitude, double longitude) {
    if (num_locations < MAX_LOCATIONS) {
        strncpy(locations[num_locations].name, name, sizeof(locations[num_locations].name) - 1);
        locations[num_locations].name[sizeof(locations[num_locations].name) - 1] = '\0';
        locations[num_locations].latitude = latitude;
        locations[num_locations].longitude = longitude;
        num_locations++;
    } else {
        printf("Max location limit reached!\n");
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

void find_nearest(double latitude, double longitude) {
    int nearest_index = -1;
    double min_distance = INFINITY;

    for (int i = 0; i < num_locations; i++) {
        double distance = haversine_distance(latitude, longitude, locations[i].latitude, locations[i].longitude);
        if (distance < min_distance) {
            min_distance = distance;
            nearest_index = i;
        }
    }

    if (nearest_index != -1) {
        printf("Nearest location is: %s (%.2f km away)\n", locations[nearest_index].name, min_distance);
    } else {
        printf("No locations available.\n");
    }
}

void display_locations() {
    printf("List of Locations:\n");
    for (int i = 0; i < num_locations; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

int main() {
    add_location("Statue of Liberty", 40.6892, -74.0445);
    add_location("Eiffel Tower", 48.8584, 2.2945);
    add_location("Sydney Opera House", -33.8568, 151.2153);
    add_location("Great Wall of China", 40.4319, 116.5704);
    add_location("Christ the Redeemer", -22.9519, -43.2105);
    
    while (1) {
        double user_latitude, user_longitude;
        printf("Enter your current latitude: ");
        if (scanf("%lf", &user_latitude) != 1) break;
        
        printf("Enter your current longitude: ");
        if (scanf("%lf", &user_longitude) != 1) break;

        find_nearest(user_latitude, user_longitude);
        display_locations();
        
        char choice[10];
        printf("Do you want to find another location? (yes/no): ");
        scanf("%s", choice);
        if (strcmp(choice, "no") == 0) {
            break;
        }
    }

    return 0;
}