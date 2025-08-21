//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPS_Data;

// Function to generate random GPS data
GPS_Data generate_random_GPS_data() {
    GPS_Data data;
    data.latitude = (rand() % 180) - 90;
    data.longitude = (rand() % 360) - 180;
    data.altitude = rand() % 10000;
    data.speed = rand() % 100;
    data.heading = rand() % 360;
    return data;
}

// Function to simulate GPS navigation
void GPS_navigation(GPS_Data *current_location, GPS_Data *destination) {
    // Calculate the distance between the current location and the destination
    double distance = sqrt(pow(current_location->latitude - destination->latitude, 2) + pow(current_location->longitude - destination->longitude, 2));

    // Calculate the heading from the current location to the destination
    double heading = atan2(destination->latitude - current_location->latitude, destination->longitude - current_location->longitude);

    // Set the speed to a constant value
    double speed = 50;

    // While the distance is greater than zero, continue navigating
    while (distance > 0) {
        // Update the current location based on the speed and heading
        current_location->latitude += speed * cos(heading) * 0.001;
        current_location->longitude += speed * sin(heading) * 0.001;

        // Recalculate the distance and heading
        distance = sqrt(pow(current_location->latitude - destination->latitude, 2) + pow(current_location->longitude - destination->longitude, 2));
        heading = atan2(destination->latitude - current_location->latitude, destination->longitude - current_location->longitude);
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Generate random GPS data for the current location and the destination
    GPS_Data current_location = generate_random_GPS_data();
    GPS_Data destination = generate_random_GPS_data();

    // Simulate GPS navigation
    GPS_navigation(&current_location, &destination);

    // Print the final destination
    printf("Destination reached: %.2f, %.2f\n", destination.latitude, destination.longitude);

    return 0;
}