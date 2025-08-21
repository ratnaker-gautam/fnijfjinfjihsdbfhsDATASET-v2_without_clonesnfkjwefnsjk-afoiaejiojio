//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// GPS Coordinates
#define LATITUDE 37.7749
#define LONGITUDE -122.4194

// Earth's Radius in km
#define EARTH_RADIUS 6371

// User's current position
struct position {
    double latitude;
    double longitude;
};

// GPS data structure
struct gps_data {
    int num_satellites;
    struct position position;
};

// Function to calculate distance between two coordinates in km
double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Function to generate random GPS data
void generate_gps_data(struct gps_data* gps_data) {
    srand(time(NULL));
    gps_data->num_satellites = rand() % 10 + 4; // Minimum 4 satellites required for accurate positioning
    gps_data->position.latitude = LATITUDE + (rand() % 100) / 100; // Randomly shift latitude by up to 0.01 degrees
    gps_data->position.longitude = LONGITUDE + (rand() % 100) / 100; // Randomly shift longitude by up to 0.01 degrees
}

// Function to display GPS data
void display_gps_data(struct gps_data gps_data) {
    printf("Number of satellites: %d\n", gps_data.num_satellites);
    printf("Latitude: %.6f\n", gps_data.position.latitude);
    printf("Longitude: %.6f\n", gps_data.position.longitude);
}

int main() {
    struct gps_data gps_data;
    generate_gps_data(&gps_data);
    display_gps_data(gps_data);

    return 0;
}