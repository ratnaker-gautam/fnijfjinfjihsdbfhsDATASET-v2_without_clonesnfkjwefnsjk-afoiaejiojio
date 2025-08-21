//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define EARTH_RADIUS 6371.01

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} coordinate_t;

typedef struct {
    coordinate_t current_position;
    coordinate_t destination;
    double distance_to_destination;
    double bearing_to_destination;
    double time_to_destination;
} gps_data_t;

void generate_random_coordinate(coordinate_t *coordinate) {
    coordinate->latitude = 90.0 * (2.0 * (double)rand() / RAND_MAX - 1.0);
    coordinate->longitude = 180.0 * (2.0 * (double)rand() / RAND_MAX - 1.0);
    coordinate->altitude = 0.0;
}

void initialize_gps_data(gps_data_t *gps_data, coordinate_t current_position, coordinate_t destination) {
    gps_data->current_position = current_position;
    gps_data->destination = destination;
    gps_data->distance_to_destination = 0.0;
    gps_data->bearing_to_destination = 0.0;
    gps_data->time_to_destination = 0.0;
}

void update_gps_data(gps_data_t *gps_data) {
    double delta_latitude = gps_data->destination.latitude - gps_data->current_position.latitude;
    double delta_longitude = gps_data->destination.longitude - gps_data->current_position.longitude;
    double delta_altitude = gps_data->destination.altitude - gps_data->current_position.altitude;

    gps_data->distance_to_destination = sqrt(pow(delta_latitude, 2) + pow(delta_longitude, 2) + pow(delta_altitude, 2));
    gps_data->bearing_to_destination = atan2(delta_longitude, delta_latitude);
    gps_data->time_to_destination = gps_data->distance_to_destination / 100.0; // Assuming a speed of 100 km/h
}

void print_gps_data(gps_data_t gps_data) {
    printf("Current Position:\n");
    printf("  Latitude: %.6f\n", gps_data.current_position.latitude);
    printf("  Longitude: %.6f\n", gps_data.current_position.longitude);
    printf("  Altitude: %.6f\n", gps_data.current_position.altitude);

    printf("Destination:\n");
    printf("  Latitude: %.6f\n", gps_data.destination.latitude);
    printf("  Longitude: %.6f\n", gps_data.destination.longitude);
    printf("  Altitude: %.6f\n", gps_data.destination.altitude);

    printf("Distance to Destination: %.2f km\n", gps_data.distance_to_destination);
    printf("Bearing to Destination: %.2f degrees\n", gps_data.bearing_to_destination);
    printf("Time to Destination: %.2f hours\n", gps_data.time_to_destination);
}

int main() {
    srand(time(NULL));

    coordinate_t current_position;
    generate_random_coordinate(&current_position);

    coordinate_t destination;
    generate_random_coordinate(&destination);

    gps_data_t gps_data;
    initialize_gps_data(&gps_data, current_position, destination);

    while (gps_data.distance_to_destination > 0.0) {
        update_gps_data(&gps_data);
        print_gps_data(gps_data);
    }

    printf("Destination reached.\n");

    return 0;
}