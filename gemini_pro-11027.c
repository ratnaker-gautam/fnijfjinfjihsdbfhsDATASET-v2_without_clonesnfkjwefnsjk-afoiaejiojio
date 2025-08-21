//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double course;
} GPSData;

// Function to generate random GPS data
GPSData generateGPSData() {
    GPSData data;
    data.latitude = (rand() % 180) - 90;
    data.longitude = (rand() % 360) - 180;
    data.altitude = (rand() % 10000);
    data.speed = (rand() % 100);
    data.course = (rand() % 360);
    return data;
}

// Function to simulate GPS navigation
void simulateGPSNavigation() {
    // Initialize GPS data
    GPSData data = generateGPSData();
    
    // Simulate GPS navigation
    while (1) {
        // Update GPS data
        data = generateGPSData();
        
        // Print GPS data
        printf("Latitude: %.6f\n", data.latitude);
        printf("Longitude: %.6f\n", data.longitude);
        printf("Altitude: %.2f\n", data.altitude);
        printf("Speed: %.2f\n", data.speed);
        printf("Course: %.2f\n", data.course);
        
        // Sleep for 1 second
        sleep(1);
    }
}

// Main function
int main() {
    // Simulate GPS navigation
    simulateGPSNavigation();
    
    return 0;
}