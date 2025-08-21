//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPSData;

// Define the simulation parameters
#define SIM_DURATION 300 // Simulation duration in seconds
#define GPS_UPDATE_INTERVAL 1 // GPS update interval in seconds
#define MAX_SPEED 100 // Maximum speed in km/h
#define MAX_ACCELERATION 5 // Maximum acceleration in m/s^2

// Initialize the random number generator
void init_random() {
    srand(time(NULL));
}

// Generate a random GPS data point
GPSData generate_gps_data() {
    GPSData data;
    data.latitude = (rand() / (double)RAND_MAX) * 90 - 45;
    data.longitude = (rand() / (double)RAND_MAX) * 180 - 90;
    data.altitude = (rand() / (double)RAND_MAX) * 5000;
    return data;
}

// Simulate the GPS navigation
void simulate_gps_navigation() {
    // Initialize the GPS data
    GPSData gps_data = generate_gps_data();

    // Initialize the simulation parameters
    int time_elapsed = 0;
    double speed = 0;
    double acceleration = 0;

    // Simulate the GPS navigation
    while (time_elapsed < SIM_DURATION) {
        // Update the GPS data
        gps_data = generate_gps_data();

        // Calculate the speed and acceleration
        double new_speed = speed + acceleration * GPS_UPDATE_INTERVAL;
        double new_acceleration = (new_speed - speed) / GPS_UPDATE_INTERVAL;

        // Limit the speed and acceleration
        if (new_speed > MAX_SPEED) {
            new_speed = MAX_SPEED;
        } else if (new_speed < 0) {
            new_speed = 0;
        }
        if (new_acceleration > MAX_ACCELERATION) {
            new_acceleration = MAX_ACCELERATION;
        } else if (new_acceleration < -MAX_ACCELERATION) {
            new_acceleration = -MAX_ACCELERATION;
        }

        // Update the speed and acceleration
        speed = new_speed;
        acceleration = new_acceleration;

        // Update the time elapsed
        time_elapsed += GPS_UPDATE_INTERVAL;

        // Print the GPS data
        printf("Latitude: %.6f, Longitude: %.6f, Altitude: %.2f, Speed: %.2f km/h, Acceleration: %.2f m/s^2\n", gps_data.latitude, gps_data.longitude, gps_data.altitude, speed, acceleration);
    }
}

int main() {
    // Initialize the random number generator
    init_random();

    // Simulate the GPS navigation
    simulate_gps_navigation();

    return 0;
}