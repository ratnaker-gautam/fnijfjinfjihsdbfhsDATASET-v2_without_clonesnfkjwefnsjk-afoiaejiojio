//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the GPS accuracy in meters
#define GPS_ACCURACY 10

// Define the speed of light in meters per second
#define SPEED_OF_LIGHT 299792458

// Define the number of satellites to use
#define NUM_SATELLITES 4

// Define the minimum signal strength to use in dBm
#define MIN_SIGNAL_STRENGTH -100

// Define the maximum signal strength to use in dBm
#define MAX_SIGNAL_STRENGTH -40

// Define the structure of a GPS satellite
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double signal_strength;
} gps_satellite;

// Define the structure of a GPS receiver
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} gps_receiver;

// Function to calculate the distance between two points on the Earth's surface
double distance(double lat1, double lon1, double lat2, double lon2) {
    // Convert the latitudes and longitudes to radians
    lat1 = lat1 * M_PI / 180;
    lon1 = lon1 * M_PI / 180;
    lat2 = lat2 * M_PI / 180;
    lon2 = lon2 * M_PI / 180;

    // Calculate the distance between the two points
    double dlon = lon2 - lon1;
    double dlat = lat2 - lat1;
    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Function to calculate the time of flight of a GPS signal
double time_of_flight(double distance) {
    // Calculate the time of flight in seconds
    double time_of_flight = distance / SPEED_OF_LIGHT;

    return time_of_flight;
}

// Function to generate a random GPS satellite
gps_satellite generate_gps_satellite() {
    // Generate a random latitude
    double latitude = (rand() % 180) - 90;

    // Generate a random longitude
    double longitude = (rand() % 360) - 180;

    // Generate a random altitude
    double altitude = (rand() % 20000) + 1000;

    // Generate a random signal strength
    double signal_strength = (rand() % (MAX_SIGNAL_STRENGTH - MIN_SIGNAL_STRENGTH + 1)) + MIN_SIGNAL_STRENGTH;

    // Return the GPS satellite
    gps_satellite satellite = {latitude, longitude, altitude, signal_strength};
    return satellite;
}

// Function to generate a random GPS receiver
gps_receiver generate_gps_receiver() {
    // Generate a random latitude
    double latitude = (rand() % 180) - 90;

    // Generate a random longitude
    double longitude = (rand() % 360) - 180;

    // Generate a random altitude
    double altitude = (rand() % 20000) + 1000;

    // Generate a random speed
    double speed = (rand() % 100) + 1;

    // Generate a random heading
    double heading = (rand() % 360);

    // Return the GPS receiver
    gps_receiver receiver = {latitude, longitude, altitude, speed, heading};
    return receiver;
}

// Main function
int main() {
    // Generate a random GPS receiver
    gps_receiver receiver = generate_gps_receiver();

    // Generate a random array of GPS satellites
    gps_satellite satellites[NUM_SATELLITES];
    for (int i = 0; i < NUM_SATELLITES; i++) {
        satellites[i] = generate_gps_satellite();
    }

    // Calculate the distances between the receiver and each satellite
    double distances[NUM_SATELLITES];
    for (int i = 0; i < NUM_SATELLITES; i++) {
        distances[i] = distance(receiver.latitude, receiver.longitude, satellites[i].latitude, satellites[i].longitude);
    }

    // Calculate the time of flight of each GPS signal
    double times_of_flight[NUM_SATELLITES];
    for (int i = 0; i < NUM_SATELLITES; i++) {
        times_of_flight[i] = time_of_flight(distances[i]);
    }

    // Calculate the position of the receiver
    double latitude = 0;
    double longitude = 0;
    double altitude = 0;
    for (int i = 0; i < NUM_SATELLITES; i++) {
        latitude += satellites[i].latitude - times_of_flight[i] * receiver.speed * sin(receiver.heading) / SPEED_OF_LIGHT;
        longitude += satellites[i].longitude - times_of_flight[i] * receiver.speed * cos(receiver.heading) / SPEED_OF_LIGHT;
        altitude += satellites[i].altitude - times_of_flight[i] * receiver.speed * sin(receiver.heading) / SPEED_OF_LIGHT;
    }
    latitude /= NUM_SATELLITES;
    longitude /= NUM_SATELLITES;
    altitude /= NUM_SATELLITES;

    // Print the position of the receiver
    printf("Latitude: %.6f\n", latitude);
    printf("Longitude: %.6f\n", longitude);
    printf("Altitude: %.6f\n", altitude);

    return 0;
}