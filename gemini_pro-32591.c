//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the GPS receiver's accuracy in meters
#define GPS_ACCURACY 10

// Define the maximum number of satellites that can be used for navigation
#define MAX_SATELLITES 12

// Define the structure of a GPS satellite
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPS_SATELLITE;

// Define the structure of a GPS receiver
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    int num_satellites;
    GPS_SATELLITE satellites[MAX_SATELLITES];
} GPS_RECEIVER;

// Function to calculate the distance between two points on the Earth's surface
double distance(double lat1, double lon1, double lat2, double lon2) {
    // Convert the latitudes and longitudes to radians
    lat1 = lat1 * M_PI / 180;
    lon1 = lon1 * M_PI / 180;
    lat2 = lat2 * M_PI / 180;
    lon2 = lon2 * M_PI / 180;

    // Calculate the difference between the latitudes and longitudes
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    // Calculate the distance using the Haversine formula
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Function to simulate a GPS receiver
void simulate_gps(GPS_RECEIVER *receiver) {
    // Generate a random number of satellites
    receiver->num_satellites = rand() % MAX_SATELLITES + 1;

    // Generate random latitudes, longitudes, and altitudes for the satellites
    for (int i = 0; i < receiver->num_satellites; i++) {
        receiver->satellites[i].latitude = (rand() % 180) - 90;
        receiver->satellites[i].longitude = (rand() % 360) - 180;
        receiver->satellites[i].altitude = (rand() % 20000) + 20000;
    }

    // Calculate the receiver's latitude, longitude, and altitude
    double sum_latitudes = 0;
    double sum_longitudes = 0;
    double sum_altitudes = 0;
    for (int i = 0; i < receiver->num_satellites; i++) {
        // Calculate the distance between the receiver and the satellite
        double d = distance(receiver->satellites[i].latitude, receiver->satellites[i].longitude, receiver->latitude, receiver->longitude);

        // Add the satellite's latitude, longitude, and altitude to the sums
        sum_latitudes += receiver->satellites[i].latitude * d;
        sum_longitudes += receiver->satellites[i].longitude * d;
        sum_altitudes += receiver->satellites[i].altitude * d;
    }

    // Calculate the receiver's latitude, longitude, and altitude
    receiver->latitude = sum_latitudes / receiver->num_satellites;
    receiver->longitude = sum_longitudes / receiver->num_satellites;
    receiver->altitude = sum_altitudes / receiver->num_satellites;

    // Add some random noise to the receiver's position
    receiver->latitude += (rand() % (2 * GPS_ACCURACY)) - GPS_ACCURACY;
    receiver->longitude += (rand() % (2 * GPS_ACCURACY)) - GPS_ACCURACY;
    receiver->altitude += (rand() % (2 * GPS_ACCURACY)) - GPS_ACCURACY;
}

// Function to print the GPS receiver's position
void print_gps(GPS_RECEIVER *receiver) {
    printf("Latitude: %f degrees\n", receiver->latitude);
    printf("Longitude: %f degrees\n", receiver->longitude);
    printf("Altitude: %f meters\n\n", receiver->altitude);
}

// Main function
int main() {
    // Create a GPS receiver
    GPS_RECEIVER receiver;

    // Simulate the GPS receiver
    simulate_gps(&receiver);

    // Print the GPS receiver's position
    print_gps(&receiver);

    return 0;
}