//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LENGTH 50

typedef struct {
    double latitude;
    double longitude;
} Location;

void get_user_input(Location *destination) {
    printf("Enter destination latitude: ");
    scanf("%lf", &destination->latitude);
    printf("Enter destination longitude: ");
    scanf("%lf", &destination->longitude);
}

Location current_location = { 40.7128, -74.0060 }; // New York City
Location user_destination;

void calculate_distance(Location current, Location destination) {
    double lat_diff = fabs(destination.latitude - current.latitude);
    double lon_diff = fabs(destination.longitude - current.longitude);

    double distance = sqrt(pow(lat_diff, 2) + pow(lon_diff, 2)) * 6371; // Earth radius in Km

    printf("Distance to destination: %.2f km\n", distance);
}

void display_directions(Location current, Location destination) {
    double delta_lat = destination.latitude - current.latitude;
    double delta_lon = destination.longitude - current.longitude;

    if (delta_lat > 0) {
        printf("Travel North for %.2f degrees\n", delta_lat);
    } else {
        printf("Travel South for %.2f degrees\n", -delta_lat);
    }

    if (delta_lon > 0) {
        printf("Travel East for %.2f degrees\n", delta_lon);
    } else {
        printf("Travel West for %.2f degrees\n", -delta_lon);
    }
}

int main() {
    Location user_destination;

    printf("Current location: (%lf, %lf)\n", current_location.latitude, current_location.longitude);
    get_user_input(&user_destination);

    calculate_distance(current_location, user_destination);
    display_directions(current_location, user_destination);

    return 0;
}