//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define EARTH_RADIUS 6378.137 // km

typedef struct {
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location currentLocation;
    double speed; // km/h
    double bearing; // degrees
} Vehicle;

// Returns the distance between two locations in kilometers
double distance(Location loc1, Location loc2) {
    double dLat = (loc2.latitude - loc1.latitude) * (M_PI / 180.0);
    double dLon = (loc2.longitude - loc1.longitude) * (M_PI / 180.0);
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(loc1.latitude * (M_PI / 180.0)) * cos(loc2.latitude * (M_PI / 180.0)) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

int main() {
    srand(time(NULL));

    // Initialize the vehicle
    Vehicle vehicle = {
        .currentLocation = {
            .latitude = 40.7484,
            .longitude = -73.9857
        },
        .speed = 50.0, // km/h
        .bearing = 90.0 // degrees
    };

    // Simulate GPS navigation
    while (1) {
        // Update the vehicle's location
        double dLat = vehicle.speed * cos(vehicle.bearing * (M_PI / 180.0)) * (1 / 3600.0);
        double dLon = vehicle.speed * sin(vehicle.bearing * (M_PI / 180.0)) * (1 / 3600.0) / cos(vehicle.currentLocation.latitude * (M_PI / 180.0));
        vehicle.currentLocation.latitude += dLat;
        vehicle.currentLocation.longitude += dLon;

        // Generate a random event (e.g. turn, speed up, slow down)
        int event = rand() % 5;
        switch (event) {
            case 0: // Turn left
                vehicle.bearing -= 30.0;
                break;
            case 1: // Turn right
                vehicle.bearing += 30.0;
                break;
            case 2: // Speed up
                vehicle.speed += 10.0;
                break;
            case 3: // Slow down
                if (vehicle.speed > 0.0) {
                    vehicle.speed -= 10.0;
                }
                break;
            default: // No event
                break;
        }

        // Print the vehicle's current location and speed
        printf("Latitude: %.6f\n", vehicle.currentLocation.latitude);
        printf("Longitude: %.6f\n", vehicle.currentLocation.longitude);
        printf("Speed: %.1f km/h\n", vehicle.speed);
        printf("Bearing: %.1f degrees\n", vehicle.bearing);
        printf("\n");

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}