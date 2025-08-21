//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// structure to hold GPS data
struct GPSData {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
};

// function to calculate distance between two GPS coordinates
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double R = 6371; // radius of the earth in kilometers
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat/2) * sin(dLat/2) + cos(lat1) * cos(lat2) * sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return R * c;
}

// function to calculate bearing between two GPS coordinates
double calculateBearing(double lat1, double lon1, double lat2, double lon2) {
    double y = sin(lon2 - lon1) * cos(lat2);
    double x = cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(lon2 - lon1);
    double bearing = atan2(y, x);
    return bearing;
}

int main() {
    int choice;
    struct GPSData currentLocation, destination;

    // initialize current location
    currentLocation.latitude = 37.7749;
    currentLocation.longitude = -122.4194;
    currentLocation.altitude = 0;
    currentLocation.speed = 0;
    currentLocation.heading = 0;

    // initialize destination
    destination.latitude = 40.7128;
    destination.longitude = -74.0060;
    destination.altitude = 0;
    destination.speed = 0;
    destination.heading = 0;

    do {
        printf("GPS Navigation System\n");
        printf("1. Set Destination\n");
        printf("2. Show Current Location\n");
        printf("3. Navigate to Destination\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter Destination Latitude: ");
                scanf("%lf", &destination.latitude);
                printf("Enter Destination Longitude: ");
                scanf("%lf", &destination.longitude);
                printf("Destination set successfully.\n");
                break;

            case 2:
                printf("Current Location:\n");
                printf("Latitude: %.6lf\n", currentLocation.latitude);
                printf("Longitude: %.6lf\n", currentLocation.longitude);
                break;

            case 3:
                double distance = calculateDistance(currentLocation.latitude, currentLocation.longitude, destination.latitude, destination.longitude);
                double bearing = calculateBearing(currentLocation.latitude, currentLocation.longitude, destination.latitude, destination.longitude);
                printf("Navigating to Destination...\n");
                while(distance > 0.1) {
                    double step = distance / 100;
                    currentLocation.latitude += step * sin(bearing * PI / 180);
                    currentLocation.longitude += step * cos(bearing * PI / 180);
                    printf("Current Location:\n");
                    printf("Latitude: %.6lf\n", currentLocation.latitude);
                    printf("Longitude: %.6lf\n", currentLocation.longitude);
                    distance -= step;
                }
                printf("Arrived at Destination.\n");
                break;

            case 4:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice!= 4);

    return 0;
}