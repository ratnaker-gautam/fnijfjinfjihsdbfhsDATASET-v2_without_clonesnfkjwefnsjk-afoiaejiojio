//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define a structure to store the GPS coordinates
typedef struct {
    float latitude;
    float longitude;
} GPSCoordinates;

// Define a function to calculate the distance between two GPS coordinates
float calculateDistance(GPSCoordinates c1, GPSCoordinates c2) {
    float dLat = c1.latitude - c2.latitude;
    float dLon = c1.longitude - c2.longitude;
    float a = sin(dLat / 2) * sin(dLat / 2) + cos(c1.latitude) * cos(c2.latitude) * sin(dLon / 2) * sin(dLon / 2);
    return 2 * 6371 * asin(sqrt(a));
}

// Define a function to get the current GPS coordinates
GPSCoordinates getCurrentGPS() {
    GPSCoordinates current;
    time_t t;
    struct tm *info;
    char buf[80];
    time(&t);
    info = localtime(&t);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", info);
    current.latitude = 51.5074;
    current.longitude = -0.1278;
    return current;
}

// Define a function to calculate the next GPS coordinates
GPSCoordinates calculateNextGPS(GPSCoordinates current, float distance) {
    GPSCoordinates next;
    next.latitude = current.latitude + (distance * cos(current.longitude * M_PI / 180));
    next.longitude = current.longitude + (distance * sin(current.longitude * M_PI / 180));
    return next;
}

int main() {
    GPSCoordinates current = getCurrentGPS();
    GPSCoordinates next = calculateNextGPS(current, 10);
    float distance = calculateDistance(current, next);
    printf("Current GPS coordinates: %f, %f\n", current.latitude, current.longitude);
    printf("Next GPS coordinates: %f, %f\n", next.latitude, next.longitude);
    printf("Distance: %.2f km\n", distance * 1000);
    return 0;
}