//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50
#define MAX_PATH_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigation;

void add_location(GPSNavigation *gps, const char *name, float lat, float lon) {
    if (gps->count < MAX_LOCATIONS) {
        strncpy(gps->locations[gps->count].name, name, MAX_NAME_LENGTH);
        gps->locations[gps->count].latitude = lat;
        gps->locations[gps->count].longitude = lon;
        gps->count++;
    } else {
        printf("Location list is full!\n");
    }
}

void list_locations(const GPSNavigation *gps) {
    printf("Saved Locations:\n");
    for (int i = 0; i < gps->count; i++) {
        printf("%d: %s (%.6f, %.6f)\n", i + 1, gps->locations[i].name,
               gps->locations[i].latitude, gps->locations[i].longitude);
    }
}

float calculate_distance(float lat1, float lon1, float lat2, float lon2) {
    // Haversine formula to calculate distance
    const float R = 6371.0; // Earth's radius in kilometers
    float dlat = (lat2 - lat1) * (3.14159 / 180);
    float dlon = (lon2 - lon1) * (3.14159 / 180);
    float a = (sinf(dlat / 2) * sinf(dlat / 2)) + 
              (cosf(lat1 * (3.14159 / 180)) * cosf(lat2 * (3.14159 / 180)) * 
              sinf(dlon / 2) * sinf(dlon / 2));
    float c = 2 * atan2f(sqrtf(a), sqrtf(1 - a));
    return R * c; // Distance in kilometers
}

void find_nearest_location(const GPSNavigation *gps, float lat, float lon) {
    float min_distance = -1;
    int nearest_index = -1;
    
    for (int i = 0; i < gps->count; i++) {
        float distance = calculate_distance(lat, lon,
                                            gps->locations[i].latitude,
                                            gps->locations[i].longitude);

        if (min_distance < 0 || distance < min_distance) {
            min_distance = distance;
            nearest_index = i;
        }
    }

    if (nearest_index >= 0) {
        printf("Nearest Location: %s (%.6f, %.6f) - Distance: %.2f km\n",
               gps->locations[nearest_index].name,
               gps->locations[nearest_index].latitude,
               gps->locations[nearest_index].longitude,
               min_distance);
    } else {
        printf("No locations available.\n");
    }
}

void show_menu() {
    printf("\nGPS Navigation Menu:\n");
    printf("1. Add Location\n");
    printf("2. List Locations\n");
    printf("3. Find Nearest Location\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

int main() {
    GPSNavigation gps;
    gps.count = 0;

    int choice;
    while (1) {
        show_menu();
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1: {
                char name[MAX_NAME_LENGTH];
                float lat, lon;
                printf("Enter Location Name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline
                printf("Enter Latitude: ");
                scanf("%f", &lat);
                printf("Enter Longitude: ");
                scanf("%f", &lon);
                add_location(&gps, name, lat, lon);
                break;
            }
            case 2:
                list_locations(&gps);
                break;
            case 3: {
                float lat, lon;
                printf("Enter your Latitude: ");
                scanf("%f", &lat);
                printf("Enter your Longitude: ");
                scanf("%f", &lon);
                find_nearest_location(&gps, lat, lon);
                break;
            }
            case 4:
                printf("Exiting GPS Navigation Simulation. Bye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}