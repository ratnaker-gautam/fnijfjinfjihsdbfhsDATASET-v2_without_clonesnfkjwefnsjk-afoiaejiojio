//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0

// GPS Coordinates structure
typedef struct {
    double latitude;
    double longitude;
} gps_coordinates_t;

// GPS Navigation functions
void gps_init(gps_coordinates_t *gps);
void gps_update(gps_coordinates_t *gps, double speed, double direction);
void gps_display(gps_coordinates_t *gps);

// Main function
int main() {
    gps_coordinates_t gps;
    gps_init(&gps);

    int choice;
    do {
        printf("GPS Navigation Simulation\n");
        printf("1. Enter GPS coordinates\n");
        printf("2. Start GPS navigation\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter GPS coordinates (latitude, longitude): ");
                scanf("%lf %lf", &gps.latitude, &gps.longitude);
                break;
            case 2:
                double speed, direction;
                printf("Enter speed (km/h): ");
                scanf("%lf", &speed);
                printf("Enter direction (degrees): ");
                scanf("%lf", &direction);
                gps_update(&gps, speed, direction);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}

// GPS initialization function
void gps_init(gps_coordinates_t *gps) {
    gps->latitude = 0.0;
    gps->longitude = 0.0;
}

// GPS update function
void gps_update(gps_coordinates_t *gps, double speed, double direction) {
    double delta_lat, delta_lon;
    double lat_rad, lon_rad;

    lat_rad = gps->latitude * PI / 180.0;
    lon_rad = gps->longitude * PI / 180.0;

    delta_lat = speed / EARTH_RADIUS * cos(lat_rad) * cos(direction);
    delta_lon = speed / EARTH_RADIUS * cos(lat_rad) * sin(direction);

    gps->latitude += delta_lat;
    gps->longitude += delta_lon;
}

// GPS display function
void gps_display(gps_coordinates_t *gps) {
    double lat_deg, lon_deg;

    lat_deg = gps->latitude * 180.0 / PI;
    lon_deg = gps->longitude * 180.0 / PI;

    printf("Current GPS coordinates: %.2f°N, %.2f°E\n", lat_deg, lon_deg);
}