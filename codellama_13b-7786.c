//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
} Location;

typedef struct {
    double speed;
    double heading;
} Velocity;

typedef struct {
    Location current_location;
    Velocity current_velocity;
} GPS_Info;

void update_gps_info(GPS_Info* info, double time_delta) {
    // Calculate new location based on current location, speed, and heading
    double distance = info->current_velocity.speed * time_delta;
    double new_latitude = info->current_location.latitude + (distance / 111300) * cos(info->current_location.latitude * (PI / 180));
    double new_longitude = info->current_location.longitude + (distance / (111300 * cos(info->current_location.latitude * (PI / 180)))) * cos(info->current_location.longitude * (PI / 180));
    info->current_location.latitude = new_latitude;
    info->current_location.longitude = new_longitude;

    // Calculate new velocity based on current heading and speed
    double new_speed = info->current_velocity.speed + (time_delta * 0.5) * (rand() % 20 - 10);
    double new_heading = info->current_velocity.heading + (time_delta * 0.5) * (rand() % 30 - 15);
    info->current_velocity.speed = new_speed;
    info->current_velocity.heading = new_heading;
}

int main() {
    // Initialize GPS information
    GPS_Info info;
    info.current_location.latitude = 37.7749;
    info.current_location.longitude = -122.4194;
    info.current_velocity.speed = 0;
    info.current_velocity.heading = 0;

    // Update GPS information every second
    for (int i = 0; i < 1000; i++) {
        update_gps_info(&info, 1);
        printf("Latitude: %f\n", info.current_location.latitude);
        printf("Longitude: %f\n", info.current_location.longitude);
        printf("Speed: %f\n", info.current_velocity.speed);
        printf("Heading: %f\n", info.current_velocity.heading);
        printf("\n");
    }

    return 0;
}