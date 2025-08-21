//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the GPS coordinate system
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPS_Coordinate;

// Define the GPS receiver object
typedef struct {
    GPS_Coordinate current_position;
    double speed;
    double heading;
} GPS_Receiver;

// Initialize the GPS receiver
void init_gps_receiver(GPS_Receiver *receiver) {
    receiver->current_position.latitude = 0.0;
    receiver->current_position.longitude = 0.0;
    receiver->current_position.altitude = 0.0;
    receiver->speed = 0.0;
    receiver->heading = 0.0;
}

// Update the GPS receiver's position
void update_gps_receiver(GPS_Receiver *receiver) {
    // Calculate the distance traveled since the last update
    double distance_traveled = receiver->speed * (1 / 3600.0);

    // Calculate the change in latitude and longitude
    double delta_latitude = distance_traveled * cos(receiver->heading * (M_PI / 180.0));
    double delta_longitude = distance_traveled * sin(receiver->heading * (M_PI / 180.0)) / cos(receiver->current_position.latitude * (M_PI / 180.0));

    // Update the receiver's position
    receiver->current_position.latitude += delta_latitude;
    receiver->current_position.longitude += delta_longitude;
}

// Get the GPS receiver's current position
GPS_Coordinate get_gps_receiver_position(GPS_Receiver *receiver) {
    return receiver->current_position;
}

// Set the GPS receiver's speed
void set_gps_receiver_speed(GPS_Receiver *receiver, double speed) {
    receiver->speed = speed;
}

// Set the GPS receiver's heading
void set_gps_receiver_heading(GPS_Receiver *receiver, double heading) {
    receiver->heading = heading;
}

// Print the GPS receiver's current position
void print_gps_receiver_position(GPS_Receiver *receiver) {
    GPS_Coordinate position = get_gps_receiver_position(receiver);
    printf("Latitude: %f, Longitude: %f, Altitude: %f\n", position.latitude, position.longitude, position.altitude);
}

// The main function
int main() {
    // Create a GPS receiver object
    GPS_Receiver receiver;

    // Initialize the GPS receiver
    init_gps_receiver(&receiver);

    // Set the GPS receiver's speed and heading
    set_gps_receiver_speed(&receiver, 10.0);
    set_gps_receiver_heading(&receiver, 90.0);

    // Update the GPS receiver's position
    update_gps_receiver(&receiver);

    // Print the GPS receiver's current position
    print_gps_receiver_position(&receiver);

    return 0;
}