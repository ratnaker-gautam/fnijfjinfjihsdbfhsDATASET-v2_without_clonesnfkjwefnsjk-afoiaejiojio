//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// GPS Coordinate Structure
typedef struct {
    double latitude;
    double longitude;
} gps_coordinate_t;

// GPS Simulation Functions
void init_gps(gps_coordinate_t* gps_data);
void update_gps(gps_coordinate_t* gps_data);

// Claude Shannon GPS Simulation
int main() {
    // Initialize GPS Data
    gps_coordinate_t gps_data;
    init_gps(&gps_data);

    // Simulate GPS Navigation
    while (1) {
        update_gps(&gps_data);
        printf("Latitude: %f\nLongitude: %f\n", gps_data.latitude, gps_data.longitude);
        sleep(1);
    }

    return 0;
}

// GPS Coordinate Initialization
void init_gps(gps_coordinate_t* gps_data) {
    // Set initial coordinates to (0,0)
    gps_data->latitude = 0;
    gps_data->longitude = 0;
}

// GPS Coordinate Update
void update_gps(gps_coordinate_t* gps_data) {
    // Generate random movement
    double distance = rand() % 1000 / 100.0;
    double bearing = rand() % 360;

    // Calculate new coordinates using Haversine formula
    double dlat = distance * sin(bearing * PI / 180);
    double dlon = distance * cos(bearing * PI / 180);
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(gps_data->latitude * PI / 180) * cos(gps_data->longitude * PI / 180) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double dlat2 = dlat * cos(bearing * PI / 180);
    double dlon2 = dlon * cos(bearing * PI / 180);
    double lat2 = gps_data->latitude + dlat2 / (6371 * c);
    double lon2 = gps_data->longitude + dlon2 / (6371 * c * cos(gps_data->latitude * PI / 180));

    // Update GPS coordinates
    gps_data->latitude = lat2;
    gps_data->longitude = lon2;
}