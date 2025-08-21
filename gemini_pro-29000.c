//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPS_Data;

// Function to simulate GPS data
GPS_Data simulate_gps_data(void)
{
    // Generate random GPS data
    GPS_Data gps_data;
    gps_data.latitude = 37.382222; // San Francisco, CA
    gps_data.longitude = -122.084167; // San Francisco, CA
    gps_data.altitude = 100.0; // meters
    gps_data.speed = 50.0; // kilometers per hour
    gps_data.heading = 90.0; // degrees

    // Return the GPS data
    return gps_data;
}

// Function to display GPS data
void display_gps_data(GPS_Data gps_data)
{
    // Print the GPS data
    printf("Latitude: %f\n", gps_data.latitude);
    printf("Longitude: %f\n", gps_data.longitude);
    printf("Altitude: %f\n", gps_data.altitude);
    printf("Speed: %f\n", gps_data.speed);
    printf("Heading: %f\n", gps_data.heading);
}

// Main function
int main(void)
{
    // Simulate GPS data
    GPS_Data gps_data = simulate_gps_data();

    // Display the GPS data
    display_gps_data(gps_data);

    return 0;
}