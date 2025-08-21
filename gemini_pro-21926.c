//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Simulated GPS device structure
struct gps_device {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
};

// Simulated GPS data
struct gps_data {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
    time_t timestamp;
};

// Function to generate simulated GPS data
struct gps_data generate_gps_data(struct gps_device *device) {
    // Create a new GPS data object
    struct gps_data data;

    // Generate random values for the GPS data
    data.latitude = device->latitude + (rand() % 100) / 100.0;
    data.longitude = device->longitude + (rand() % 100) / 100.0;
    data.altitude = device->altitude + (rand() % 100) / 100.0;
    data.speed = device->speed + (rand() % 100) / 100.0;
    data.heading = device->heading + (rand() % 100) / 100.0;

    // Get the current timestamp
    time_t timestamp = time(NULL);

    // Set the timestamp in the GPS data object
    data.timestamp = timestamp;

    return data;
}

// Function to simulate a GPS device
void simulate_gps_device(struct gps_device *device) {
    // Generate a new GPS data object
    struct gps_data data = generate_gps_data(device);

    // Print the GPS data
    printf("Latitude: %f\n", data.latitude);
    printf("Longitude: %f\n", data.longitude);
    printf("Altitude: %f\n", data.altitude);
    printf("Speed: %f\n", data.speed);
    printf("Heading: %f\n", data.heading);
    printf("Timestamp: %s\n", ctime(&data.timestamp));

    // Update the GPS device with the new data
    device->latitude = data.latitude;
    device->longitude = data.longitude;
    device->altitude = data.altitude;
    device->speed = data.speed;
    device->heading = data.heading;
}

int main() {
    // Create a new GPS device object
    struct gps_device device;

    // Initialize the GPS device with some initial values
    device.latitude = 37.421998;
    device.longitude = 122.084066;
    device.altitude = 100.0;
    device.speed = 0.0;
    device.heading = 0.0;

    // Simulate the GPS device for 10 seconds
    for (int i = 0; i < 10; i++) {
        simulate_gps_device(&device);
        sleep(1);
    }

    return 0;
}