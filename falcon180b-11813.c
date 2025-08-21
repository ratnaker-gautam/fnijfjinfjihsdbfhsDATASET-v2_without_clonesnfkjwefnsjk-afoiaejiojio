//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0

// Define the structure for the GPS data
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double course;
    time_t timestamp;
} gps_data_t;

void get_gps_data(gps_data_t *data) {
    data->latitude = rand() % 180 - 90;
    data->longitude = rand() % 360 - 180;
    data->altitude = rand() % 1000;
    data->speed = rand() % 100;
    data->course = rand() % 360;
    data->timestamp = time(NULL);
}

void print_gps_data(gps_data_t *data) {
    printf("Latitude: %.2f\n", data->latitude);
    printf("Longitude: %.2f\n", data->longitude);
    printf("Altitude: %d meters\n", (int)data->altitude);
    printf("Speed: %.2f km/h\n", data->speed * 3.6);
    printf("Course: %.2f degrees\n", data->course);
    printf("Timestamp: %s\n", ctime(&data->timestamp));
}

int main() {
    gps_data_t gps_data;

    srand(time(NULL));

    // Simulate GPS data for 10 seconds
    for (int i = 0; i < 10; i++) {
        get_gps_data(&gps_data);
        print_gps_data(&gps_data);
        sleep(1);
    }

    return 0;
}