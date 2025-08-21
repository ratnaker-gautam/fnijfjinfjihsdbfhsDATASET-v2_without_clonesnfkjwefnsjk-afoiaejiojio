//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} Position;

typedef struct {
    double speed;
    double heading;
} Velocity;

typedef struct {
    Position position;
    Velocity velocity;
} GPSData;

GPSData generateGPSData(Position position, Velocity velocity, double time_step) {
    GPSData gps_data;

    gps_data.position.latitude = position.latitude + velocity.speed * cos(velocity.heading * PI / 180.0) * time_step;
    gps_data.position.longitude = position.longitude + velocity.speed * sin(velocity.heading * PI / 180.0) * time_step;
    gps_data.position.altitude = position.altitude + velocity.speed * tan(velocity.heading * PI / 180.0) * time_step;

    gps_data.velocity.speed = velocity.speed;
    gps_data.velocity.heading = velocity.heading;

    return gps_data;
}

void printGPSData(GPSData gps_data) {
    printf("Latitude: %.6f\n", gps_data.position.latitude);
    printf("Longitude: %.6f\n", gps_data.position.longitude);
    printf("Altitude: %.2f\n", gps_data.position.altitude);
    printf("Speed: %.2f\n", gps_data.velocity.speed);
    printf("Heading: %.2f\n", gps_data.velocity.heading);
}

int main() {
    Position initial_position = {37.33233141, -122.0312186, 0.0};
    Velocity initial_velocity = {0.0, 0.0};
    double time_step = 1.0;
    int num_steps = 100;

    for (int i = 0; i < num_steps; i++) {
        GPSData gps_data = generateGPSData(initial_position, initial_velocity, time_step);
        printGPSData(gps_data);
        printf("\n");
    }

    return 0;
}