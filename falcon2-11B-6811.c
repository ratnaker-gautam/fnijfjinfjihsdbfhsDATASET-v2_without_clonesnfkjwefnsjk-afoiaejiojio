//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: artistic
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Set up GPS coordinates
    double latitude = 37.7749;
    double longitude = -122.4194;

    // Calculate distance and direction to destination
    double destinationLatitude = 37.7699;
    double destinationLongitude = -122.4054;

    double distance = 0.5;
    double angle = atan2(destinationLatitude - latitude, destinationLongitude - longitude) * 180 / M_PI;

    // Simulate GPS navigation
    printf("You are currently at coordinates %f, %f\n", latitude, longitude);
    printf("Your destination is %.2f miles away, at coordinates %f, %f\n", distance, destinationLatitude, destinationLongitude);
    printf("You need to travel %.2f degrees to reach your destination\n", angle);

    // Draw artistic lines
    printf("\n");
    printf("------------------\n");
    printf("| ");
    for (int i = 0; i <= 80; i++) {
        if (i == 40 || i == 60) {
            printf("* ");
        } else {
            printf("- ");
        }
    }
    printf("|\n");
    printf("------------------\n");
    printf("| ");
    for (int i = 0; i <= 80; i++) {
        if (i == 40 || i == 60) {
            printf("* ");
        } else {
            printf("- ");
        }
    }
    printf("|\n");
    printf("------------------\n");
    printf("| ");
    for (int i = 0; i <= 80; i++) {
        if (i == 40 || i == 60) {
            printf("* ");
        } else {
            printf("- ");
        }
    }
    printf("|\n");
    printf("------------------\n");

    return 0;
}