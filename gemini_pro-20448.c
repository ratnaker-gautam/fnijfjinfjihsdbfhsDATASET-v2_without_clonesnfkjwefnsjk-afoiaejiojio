//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the GPS data structure
typedef struct gps_data {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
    char timestamp[20];
} gps_data;

// Define the GPS simulator function
void gps_simulator(gps_data *data) {
    // Generate random GPS data
    data->latitude = 48.858093 + (rand() % 1000) / 100000.0;
    data->longitude = 2.294694 + (rand() % 1000) / 100000.0;
    data->altitude = 100 + (rand() % 100);
    data->speed = 50 + (rand() % 20);
    data->heading = 90 + (rand() % 45);
    
    // Generate a timestamp
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(data->timestamp, sizeof(data->timestamp), "%Y-%m-%d %H:%M:%S", tm);
}

// Main function
int main() {
    // Create a GPS data object
    gps_data data;
    
    // Loop forever, simulating GPS data
    while (1) {
        // Generate GPS data
        gps_simulator(&data);
        
        // Print the GPS data
        printf("Latitude: %f\n", data.latitude);
        printf("Longitude: %f\n", data.longitude);
        printf("Altitude: %f\n", data.altitude);
        printf("Speed: %f\n", data.speed);
        printf("Heading: %f\n", data.heading);
        printf("Timestamp: %s\n\n", data.timestamp);
        
        // Sleep for 1 second
        sleep(1);
    }
    
    return 0;
}