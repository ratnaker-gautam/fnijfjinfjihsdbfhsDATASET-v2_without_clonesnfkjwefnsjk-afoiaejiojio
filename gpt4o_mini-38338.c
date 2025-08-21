//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define MAX_POINTS 100

typedef struct {
    double latitude;
    double longitude;
} Coordinates;

typedef struct {
    char name[50];
    Coordinates location;
} PointOfInterest;

typedef struct {
    PointOfInterest points[MAX_POINTS];
    int count;
} GPSNavigationSystem;

void initializeGPS(GPSNavigationSystem *gps) {
    gps->count = 0;
}

void addPoint(GPSNavigationSystem *gps, const char *name, double lat, double lon) {
    if (gps->count < MAX_POINTS) {
        strncpy(gps->points[gps->count].name, name, 50);
        gps->points[gps->count].location.latitude = lat;
        gps->points[gps->count].location.longitude = lon;
        gps->count++;
    } else {
        printf("Maximum number of points reached!\n");
    }
}

double calculateDistance(Coordinates a, Coordinates b) {
    const double R = 6371e3; // Earth radius in meters
    double lat1_rad = a.latitude * M_PI / 180;
    double lat2_rad = b.latitude * M_PI / 180;
    double delta_lat_rad = (b.latitude - a.latitude) * M_PI / 180;
    double delta_lon_rad = (b.longitude - a.longitude) * M_PI / 180;

    double a_val = sin(delta_lat_rad / 2) * sin(delta_lat_rad / 2) +
                   cos(lat1_rad) * cos(lat2_rad) *
                   sin(delta_lon_rad / 2) * sin(delta_lon_rad / 2);
    double c_val = 2 * atan2(sqrt(a_val), sqrt(1 - a_val));

    return R * c_val; // Distance in meters
}

void findNearestPoint(GPSNavigationSystem *gps, Coordinates current_position) {
    double shortest_distance = INFINITY;
    PointOfInterest nearest_point;
    
    for (int i = 0; i < gps->count; i++) {
        double distance = calculateDistance(current_position, gps->points[i].location);
        if (distance < shortest_distance) {
            shortest_distance = distance;
            nearest_point = gps->points[i];
        }
    }
    
    if (shortest_distance < INFINITY) {
        printf("Nearest Point of Interest:\n");
        printf("Name: %s\n", nearest_point.name);
        printf("Distance: %.2f meters\n", shortest_distance);
    } else {
        printf("No points found!\n");
    }
}

void displayPoints(GPSNavigationSystem *gps) {
    printf("Points of Interest:\n");
    for (int i = 0; i < gps->count; i++) {
        printf("%d. %s (Lat: %.6f, Lon: %.6f)\n", i + 1, gps->points[i].name, gps->points[i].location.latitude, gps->points[i].location.longitude);
    }
}

int main() {
    GPSNavigationSystem gps;
    initializeGPS(&gps);

    addPoint(&gps, "Eiffel Tower", 48.8588443, 2.2943506);
    addPoint(&gps, "Statue of Liberty", 40.689247, -74.044502);
    addPoint(&gps, "Great Wall of China", 40.4319077, 116.5703749);
    addPoint(&gps, "Sydney Opera House", -33.8567844, 151.2152973);
    addPoint(&gps, "Colosseum", 41.8902102, 12.492231);

    displayPoints(&gps);

    Coordinates current_position;
    printf("\nEnter your current location (latitude and longitude): ");
    scanf("%lf %lf", &current_position.latitude, &current_position.longitude);

    findNearestPoint(&gps, current_position);

    return 0;
}