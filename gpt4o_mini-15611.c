//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50
#define PI 3.14159265358979323846

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPS_Simulator;

void initialize_simulator(GPS_Simulator *sim) {
    sim->count = 0;
}

void add_location(GPS_Simulator *sim, const char *name, double latitude, double longitude) {
    if (sim->count < MAX_LOCATIONS) {
        strncpy(sim->locations[sim->count].name, name, MAX_NAME_LENGTH);
        sim->locations[sim->count].latitude = latitude;
        sim->locations[sim->count].longitude = longitude;
        sim->count++;
    } else {
        printf("Location limit reached!\n");
    }
}

double to_radians(double degree) {
    return degree * (PI / 180.0);
}

double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = to_radians(lat2 - lat1);
    double dlon = to_radians(lon2 - lon1);
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(to_radians(lat1)) * cos(to_radians(lat2)) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double radius_earth = 6371.0; // Radius of Earth in kilometers
    return radius_earth * c;
}

void find_nearest_location(GPS_Simulator *sim, double user_lat, double user_lon) {
    double min_distance = -1;
    int nearest_index = -1;

    for (int i = 0; i < sim->count; i++) {
        double distance = haversine_distance(user_lat, user_lon, sim->locations[i].latitude, sim->locations[i].longitude);
        
        if (min_distance < 0 || distance < min_distance) {
            min_distance = distance;
            nearest_index = i;
        }
    }

    if (nearest_index != -1) {
        printf("Nearest Location: %s\nDistance: %.2f km\n", 
            sim->locations[nearest_index].name, 
            min_distance);
    } else {
        printf("No locations available.\n");
    }
}

void display_locations(GPS_Simulator *sim) {
    printf("Available Locations:\n");
    for (int i = 0; i < sim->count; i++) {
        printf("%d: %s (Lat: %.6f, Long: %.6f)\n", 
               i + 1, 
               sim->locations[i].name, 
               sim->locations[i].latitude, 
               sim->locations[i].longitude);
    }
}

int main() {
    GPS_Simulator sim;
    initialize_simulator(&sim);

    add_location(&sim, "Central Park", 40.785091, -73.968285);
    add_location(&sim, "Statue of Liberty", 40.689247, -74.044502);
    add_location(&sim, "Eiffel Tower", 48.858844, 2.294351);
    add_location(&sim, "Trafalgar Square", 51.5085, -0.1280);
    add_location(&sim, "Great Wall of China", 40.431908, 116.570374);
    
    char command;
    double user_lat, user_lon;

    while (1) {
        printf("\nGPS Navigation Simulation\n");
        printf("1. Display Locations\n");
        printf("2. Find Nearest Location\n");
        printf("3. Exit\n");
        printf("Choose an option (1-3): ");
        scanf(" %c", &command);

        switch (command) {
            case '1':
                display_locations(&sim);
                break;

            case '2':
                printf("Enter your Latitude: ");
                scanf("%lf", &user_lat);
                printf("Enter your Longitude: ");
                scanf("%lf", &user_lon);
                find_nearest_location(&sim, user_lat, user_lon);
                break;

            case '3':
                printf("Exiting GPS Simulator. Goodbye!\n");
                exit(0);
            
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}