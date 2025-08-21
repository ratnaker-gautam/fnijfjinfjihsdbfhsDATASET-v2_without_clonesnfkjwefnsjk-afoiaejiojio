//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius (in kilometers)
#define EARTH_RADIUS 6371

// Define the GPS accuracy (in meters)
#define GPS_ACCURACY 10

// Define the maximum number of satellites that can be used for navigation
#define MAX_SATELLITES 12

// Define the structure of a GPS satellite
typedef struct {
    int id;
    double latitude;
    double longitude;
    double altitude;
} gps_satellite;

// Define the structure of a GPS receiver
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    int num_satellites;
    gps_satellite satellites[MAX_SATELLITES];
} gps_receiver;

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
    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Function to simulate the GPS receiver
void simulate_gps_receiver(gps_receiver *receiver) {
    // Generate a random number of satellites
    int num_satellites = rand() % MAX_SATELLITES + 1;

    // Generate the positions of the satellites
    for (int i = 0; i < num_satellites; i++) {
        receiver->satellites[i].id = i + 1;
        receiver->satellites[i].latitude = rand() % 180 - 90;
        receiver->satellites[i].longitude = rand() % 360 - 180;
        receiver->satellites[i].altitude = rand() % 20000 + 10000;
    }

    // Calculate the position of the receiver
    double sum_lat = 0;
    double sum_lon = 0;
    double sum_alt = 0;
    for (int i = 0; i < num_satellites; i++) {
        // Calculate the distance between the receiver and the satellite
        double dist = distance(receiver->latitude, receiver->longitude, receiver->satellites[i].latitude, receiver->satellites[i].longitude);

        // Add the weighted position of the satellite to the sum
        sum_lat += receiver->satellites[i].latitude * (1 / dist);
        sum_lon += receiver->satellites[i].longitude * (1 / dist);
        sum_alt += receiver->satellites[i].altitude * (1 / dist);
    }

    // Calculate the average position of the receiver
    receiver->latitude = sum_lat / num_satellites;
    receiver->longitude = sum_lon / num_satellites;
    receiver->altitude = sum_alt / num_satellites;

    // Add some random noise to the position
    receiver->latitude += (rand() % GPS_ACCURACY / 1000.0) - (GPS_ACCURACY / 2000.0);
    receiver->longitude += (rand() % GPS_ACCURACY / 1000.0) - (GPS_ACCURACY / 2000.0);
    receiver->altitude += (rand() % GPS_ACCURACY) - (GPS_ACCURACY / 2);

    // Update the number of satellites
    receiver->num_satellites = num_satellites;
}

// Function to print the position of the GPS receiver
void print_gps_receiver(gps_receiver *receiver) {
    printf("Latitude: %.6f\n", receiver->latitude);
    printf("Longitude: %.6f\n", receiver->longitude);
    printf("Altitude: %.1f m\n", receiver->altitude);
    printf("Number of satellites: %d\n", receiver->num_satellites);
}

// Main function
int main() {
    // Create a GPS receiver
    gps_receiver receiver;

    // Initialize the GPS receiver
    receiver.latitude = 0;
    receiver.longitude = 0;
    receiver.altitude = 0;
    receiver.num_satellites = 0;

    // Simulate the GPS receiver
    simulate_gps_receiver(&receiver);

    // Print the position of the GPS receiver
    print_gps_receiver(&receiver);

    return 0;
}