//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// GPS simulation parameters
#define GPS_LATITUDE_MIN -90.0
#define GPS_LATITUDE_MAX 90.0
#define GPS_LONGITUDE_MIN -180.0
#define GPS_LONGITUDE_MAX 180.0
#define GPS_ACCURACY 10.0 // in meters

// Simulated GPS device
typedef struct {
    double latitude;
    double longitude;
    double accuracy;
} gps_device;

// Initialize the GPS device with random coordinates
void gps_init(gps_device *gps) {
    // Generate random latitude and longitude
    gps->latitude = (GPS_LATITUDE_MAX - GPS_LATITUDE_MIN) * ((double)rand() / RAND_MAX) + GPS_LATITUDE_MIN;
    gps->longitude = (GPS_LONGITUDE_MAX - GPS_LONGITUDE_MIN) * ((double)rand() / RAND_MAX) + GPS_LONGITUDE_MIN;
    
    // Set accuracy
    gps->accuracy = GPS_ACCURACY;
}

// Simulate GPS movement
void gps_move(gps_device *gps) {
    // Generate random movement
    double delta_lat = (GPS_LATITUDE_MAX - GPS_LATITUDE_MIN) * ((double)rand() / RAND_MAX) / 100.0;
    double delta_lon = (GPS_LONGITUDE_MAX - GPS_LONGITUDE_MIN) * ((double)rand() / RAND_MAX) / 100.0;
    
    // Update coordinates
    gps->latitude += delta_lat;
    gps->longitude += delta_lon;
}

// Get GPS coordinates
void gps_get_coordinates(gps_device *gps, double *latitude, double *longitude) {
    // Add random noise to simulate GPS accuracy
    double noise_lat = (GPS_LATITUDE_MAX - GPS_LATITUDE_MIN) * ((double)rand() / RAND_MAX) / 100.0;
    double noise_lon = (GPS_LONGITUDE_MAX - GPS_LONGITUDE_MIN) * ((double)rand() / RAND_MAX) / 100.0;
    
    // Return coordinates
    *latitude = gps->latitude + noise_lat;
    *longitude = gps->longitude + noise_lon;
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));
    
    // Initialize GPS device
    gps_device gps;
    gps_init(&gps);
    
    // Simulate GPS movement and get coordinates
    for (int i = 0; i < 100; i++) {
        gps_move(&gps);
        
        double latitude, longitude;
        gps_get_coordinates(&gps, &latitude, &longitude);
        
        // Print coordinates
        printf("Latitude: %.6f, Longitude: %.6f\n", latitude, longitude);
    }
    
    return 0;
}