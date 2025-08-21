//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOCATIONS 100
#define BUFFER_SIZE 256

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPS;

// Function Prototypes
void addLocation(GPS *gps, const char *name, double latitude, double longitude);
void displayLocations(GPS *gps);
void findRoute(GPS *gps, const char *start, const char *end);
double calculateDistance(double lat1, double lon1, double lat2, double lon2);

int main() {
    GPS gps = { .count = 0 };
    char command[BUFFER_SIZE];

    printf("Welcome to the GPS Navigation Simulation\n");

    while (1) {
        printf("\nAvailable commands: add, display, route, exit\n");
        printf("Enter command: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "add") == 0) {
            char name[50];
            double latitude, longitude;

            printf("Enter location name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0; // Remove trailing newline

            printf("Enter latitude: ");
            scanf("%lf", &latitude);
            printf("Enter longitude: ");
            scanf("%lf", &longitude);
            getchar(); // Consume leftover newline

            addLocation(&gps, name, latitude, longitude);
            printf("Location added successfully!\n");

        } else if (strcmp(command, "display") == 0) {
            displayLocations(&gps);

        } else if (strcmp(command, "route") == 0) {
            char start[50], end[50];

            printf("Enter start location name: ");
            fgets(start, sizeof(start), stdin);
            start[strcspn(start, "\n")] = 0;

            printf("Enter end location name: ");
            fgets(end, sizeof(end), stdin);
            end[strcspn(end, "\n")] = 0;

            findRoute(&gps, start, end);

        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the GPS Navigation Simulation. Goodbye!\n");
            break;

        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}

void addLocation(GPS *gps, const char *name, double latitude, double longitude) {
    if (gps->count >= MAX_LOCATIONS) {
        printf("Error: Maximum number of locations reached.\n");
        return;
    }
    strncpy(gps->locations[gps->count].name, name, sizeof(gps->locations[gps->count].name));
    gps->locations[gps->count].latitude = latitude;
    gps->locations[gps->count].longitude = longitude;
    gps->count++;
}

void displayLocations(GPS *gps) {
    if (gps->count == 0) {
        printf("No locations available.\n");
        return;
    }
    printf("\nList of Locations:\n");
    for (int i = 0; i < gps->count; i++) {
        printf("%d. %s (Lat: %.6lf, Lon: %.6lf)\n", 
                i + 1, gps->locations[i].name, gps->locations[i].latitude, gps->locations[i].longitude);
    }
}

void findRoute(GPS *gps, const char *start, const char *end) {
    Location *startLocation = NULL;
    Location *endLocation = NULL;

    for (int i = 0; i < gps->count; i++) {
        if (strcmp(gps->locations[i].name, start) == 0) {
            startLocation = &gps->locations[i];
        }
        if (strcmp(gps->locations[i].name, end) == 0) {
            endLocation = &gps->locations[i];
        }
    }

    if (!startLocation) {
        printf("Error: Start location '%s' not found.\n", start);
        return;
    }
    if (!endLocation) {
        printf("Error: End location '%s' not found.\n", end);
        return;
    }

    double distance = calculateDistance(startLocation->latitude, startLocation->longitude,
                                        endLocation->latitude, endLocation->longitude);
    printf("Distance from '%s' to '%s' is %.2f kilometers.\n", 
           startLocation->name, endLocation->name, distance);
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Earth's radius in kilometers
    double dlat = (lat2 - lat1) * (3.14159265 / 180.0);
    double dlon = (lon2 - lon1) * (3.14159265 / 180.0);

    lat1 = lat1 * (3.14159265 / 180.0);
    lat2 = lat2 * (3.14159265 / 180.0);

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) * 
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in kilometers
}