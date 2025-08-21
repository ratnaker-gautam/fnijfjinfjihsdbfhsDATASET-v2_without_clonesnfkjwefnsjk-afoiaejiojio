//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} gps_coordinates_t;

typedef struct {
    gps_coordinates_t start_location;
    gps_coordinates_t destination_location;
    double speed;
} navigation_info_t;

typedef struct {
    double bearing;
    double distance;
} direction_t;

int main(void) {
    navigation_info_t navigation;
    direction_t direction;
    gps_coordinates_t current_location;
    gps_coordinates_t destination_location;

    printf("Welcome to the GPS Navigation Simulation!\n");
    printf("Enter the start latitude and longitude (separated by a space): ");
    scanf("%lf %lf", &navigation.start_location.latitude, &navigation.start_location.longitude);

    printf("Enter the destination latitude and longitude (separated by a space): ");
    scanf("%lf %lf", &navigation.destination_location.latitude, &navigation.destination_location.longitude);

    printf("Enter the desired speed (in meters per second): ");
    scanf("%lf", &navigation.speed);

    current_location.latitude = navigation.start_location.latitude;
    current_location.longitude = navigation.start_location.longitude;
    direction.bearing = 0.0;
    direction.distance = 0.0;

    while (current_location.latitude!= navigation.destination_location.latitude ||
           current_location.longitude!= navigation.destination_location.longitude) {
        direction.bearing = atan2(
            (navigation.destination_location.latitude - current_location.latitude),
            (navigation.destination_location.longitude - current_location.longitude)
        );
        direction.distance = sqrt(pow((navigation.destination_location.latitude - current_location.latitude), 2) +
                                   pow((navigation.destination_location.longitude - current_location.longitude), 2));

        if (direction.bearing < 0.0) {
            direction.bearing += 2 * M_PI;
        }

        if (direction.bearing > 2 * M_PI) {
            direction.bearing -= 2 * M_PI;
        }

        printf("Current location: %.2lf, %.2lf\n", current_location.latitude, current_location.longitude);
        printf("Destination: %.2lf, %.2lf\n", navigation.destination_location.latitude, navigation.destination_location.longitude);
        printf("Bearing: %.2lf degrees, Distance: %.2lf meters\n", direction.bearing, direction.distance);

        current_location.latitude += navigation.speed * cos(direction.bearing) * direction.distance / 3600.0;
        current_location.longitude += navigation.speed * sin(direction.bearing) * direction.distance / 3600.0;

        printf("Moving...\n");

        if (fabs(current_location.latitude - navigation.destination_location.latitude) < 0.00001 &&
            fabs(current_location.longitude - navigation.destination_location.longitude) < 0.00001) {
            printf("Arrived at the destination!\n");
            break;
        }
    }

    return 0;
}