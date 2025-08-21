//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPSData;

// Generate a random GPS data point
GPSData generate_gps_data() {
    GPSData data;
    data.latitude = (double)rand() / RAND_MAX * 180 - 90;
    data.longitude = (double)rand() / RAND_MAX * 360 - 180;
    data.altitude = (double)rand() / RAND_MAX * 10000;
    data.speed = (double)rand() / RAND_MAX * 100;
    data.heading = (double)rand() / RAND_MAX * 360;
    return data;
}

// Print the GPS data to the console
void print_gps_data(GPSData data) {
    printf("Latitude: %.6f\n", data.latitude);
    printf("Longitude: %.6f\n", data.longitude);
    printf("Altitude: %.2f m\n", data.altitude);
    printf("Speed: %.2f km/h\n", data.speed);
    printf("Heading: %.2f degrees\n", data.heading);
}

// Simulate the GPS navigation system
void gps_navigation() {
    // Initialize the GPS data
    GPSData data = generate_gps_data();

    // Print the initial GPS data
    printf("Initial GPS data:\n");
    print_gps_data(data);

    // Simulate the GPS navigation system
    while (1) {
        // Generate a new GPS data point
        data = generate_gps_data();

        // Print the new GPS data
        printf("\nNew GPS data:\n");
        print_gps_data(data);

        // Sleep for a second
        sleep(1);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the GPS navigation system
    gps_navigation();

    return 0;
}