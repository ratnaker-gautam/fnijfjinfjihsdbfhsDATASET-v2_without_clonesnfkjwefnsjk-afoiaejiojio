//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371 // in kilometers
#define MINUTE_IN_RADIANS (2 * PI / 60)
#define SECOND_IN_RADIANS (2 * PI / (60 * 60))

struct location {
    double latitude;
    double longitude;
};

void gps_init(struct location *location) {
    srand(time(NULL));
    location->latitude = rand() % 180 - 90;
    location->longitude = rand() % 360 - 180;
}

void gps_update(struct location *location) {
    location->latitude += rand() % 10 - 5;
    location->longitude += rand() % 10 - 5;
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    return sqrt(pow(dlat, 2) + pow(dlon * cos(lat1 * MINUTE_IN_RADIANS), 2));
}

int main() {
    struct location current_location, destination;
    gps_init(&current_location);
    gps_init(&destination);

    while (1) {
        system("clear");
        printf("Current location: %.2f, %.2f\n", current_location.latitude, current_location.longitude);
        printf("Destination: %.2f, %.2f\n", destination.latitude, destination.longitude);
        printf("Distance: %.2f kilometers\n", distance(current_location.latitude, current_location.longitude, destination.latitude, destination.longitude));

        gps_update(&current_location);
        gps_update(&destination);

        usleep(1000000); // 1 second delay
    }

    return 0;
}