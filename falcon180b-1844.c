//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

struct point {
    double latitude;
    double longitude;
};

struct point current_position;
struct point destination;
double distance;
double bearing;

void initialize() {
    srand(time(NULL));
    current_position.latitude = rand() % 180 - 90;
    current_position.longitude = rand() % 360 - 180;
    destination.latitude = rand() % 180 - 90;
    destination.longitude = rand() % 360 - 180;
    distance = 0;
    bearing = 0;
}

void calculate_distance() {
    double dlat = destination.latitude - current_position.latitude;
    double dlon = destination.longitude - current_position.longitude;
    double a = sin(dlat/2) * sin(dlat/2) + cos(current_position.latitude * PI/180) * cos(destination.latitude * PI/180) * sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    distance = EARTH_RADIUS * c;
}

void calculate_bearing() {
    double y = sin(destination.latitude * PI/180) * cos(current_position.latitude * PI/180);
    double x = cos(destination.latitude * PI/180) * sin(current_position.latitude * PI/180) - sin(destination.latitude * PI/180) * cos(current_position.latitude * PI/180) * cos(destination.longitude * PI/180 - current_position.longitude * PI/180);
    bearing = (180/PI) * atan2(y, x);
    if (bearing < 0) {
        bearing += 360;
    }
}

void display_current_position() {
    printf("Current Position: ");
    printf("Latitude: %.2f\n", current_position.latitude);
    printf("Longitude: %.2f\n", current_position.longitude);
}

void display_destination() {
    printf("Destination: ");
    printf("Latitude: %.2f\n", destination.latitude);
    printf("Longitude: %.2f\n", destination.longitude);
}

void display_distance_and_bearing() {
    printf("Distance: %.2f km\n", distance);
    printf("Bearing: %.2f degrees\n", bearing);
}

int main() {
    initialize();
    calculate_distance();
    calculate_bearing();
    display_current_position();
    display_destination();
    display_distance_and_bearing();
    return 0;
}