//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define PI 3.14159265358979323846
#define RADIUS 6371.01

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

Coordinate current_position;
Coordinate destination;

void initialize_gps() {
    current_position.latitude = rand() % 180 - 90;
    current_position.longitude = rand() % 360 - 180;
    destination.latitude = rand() % 180 - 90;
    destination.longitude = rand() % 360 - 180;
}

void print_position(Coordinate position) {
    printf("Latitude: %.2f\nLongitude: %.2f\n", position.latitude, position.longitude);
}

void calculate_distance(Coordinate position1, Coordinate position2) {
    double dLat = position2.latitude - position1.latitude;
    double dLon = position2.longitude - position1.longitude;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(position1.latitude * PI / 180) * cos(position2.latitude * PI / 180) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = RADIUS * c;
    printf("Distance between current position and destination: %.2f km\n", distance);
}

void get_directions(Coordinate position1, Coordinate position2) {
    double dLat = position2.latitude - position1.latitude;
    double dLon = position2.longitude - position1.longitude;
    double y = sin(dLon) * cos(position1.latitude);
    double x = cos(position2.latitude) * sin(position1.latitude) - sin(position2.latitude) * cos(position1.latitude) * cos(dLon);
    double bearing = atan2(y, x);
    printf("Bearing to destination: %.2f degrees\n", bearing * 180 / PI);
}

int main() {
    srand(time(NULL));
    initialize_gps();
    print_position(current_position);
    print_position(destination);
    calculate_distance(current_position, destination);
    get_directions(current_position, destination);
    return 0;
}