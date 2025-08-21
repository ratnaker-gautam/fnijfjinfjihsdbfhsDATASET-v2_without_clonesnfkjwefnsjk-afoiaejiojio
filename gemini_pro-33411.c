//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Simulate a GPS receiver
struct gps_receiver {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
};

// Initialize a GPS receiver
void gps_init(struct gps_receiver *receiver) {
    receiver->latitude = 37.422408;
    receiver->longitude = -122.084067;
    receiver->altitude = 100;
    receiver->speed = 0;
    receiver->heading = 0;
}

// Update the GPS receiver's position
void gps_update(struct gps_receiver *receiver, double dt) {
    // Update the receiver's position based on its speed and heading
    receiver->latitude += dt * receiver->speed * cos(receiver->heading);
    receiver->longitude += dt * receiver->speed * sin(receiver->heading);

    // Update the receiver's altitude based on its speed and heading
    receiver->altitude += dt * receiver->speed * sin(receiver->heading);

    // Update the receiver's speed and heading
    receiver->speed += dt * 0.1;
    receiver->heading += dt * 0.05;
}

// Print the GPS receiver's position
void gps_print(struct gps_receiver *receiver) {
    printf("Latitude: %f\n", receiver->latitude);
    printf("Longitude: %f\n", receiver->longitude);
    printf("Altitude: %f\n", receiver->altitude);
    printf("Speed: %f\n", receiver->speed);
    printf("Heading: %f\n", receiver->heading);
}

// Main function
int main() {
    // Initialize the GPS receiver
    struct gps_receiver receiver;
    gps_init(&receiver);

    // Update the GPS receiver's position for 10 seconds
    for (int i = 0; i < 10; i++) {
        gps_update(&receiver, 1);
    }

    // Print the GPS receiver's position
    gps_print(&receiver);

    return 0;
}