//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Donald Knuth
#include <stdlib.h>
#include <math.h>

typedef struct {
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location current_location;
    double heading;
} Navigator;

void init_navigator(Navigator *navigator, double latitude, double longitude, double heading) {
    navigator->current_location.latitude = latitude;
    navigator->current_location.longitude = longitude;
    navigator->heading = heading;
}

void move_forward(Navigator *navigator, double distance) {
    double radians = navigator->heading * M_PI / 180.0;
    double dx = distance * cos(radians);
    double dy = distance * sin(radians);
    navigator->current_location.latitude += dy;
    navigator->current_location.longitude += dx;
}

void turn_left(Navigator *navigator, double angle) {
    navigator->heading += angle;
}

void turn_right(Navigator *navigator, double angle) {
    navigator->heading -= angle;
}

void print_location(Location location) {
    printf("Latitude: %.6f, Longitude: %.6f\n", location.latitude, location.longitude);
}

int main() {
    Navigator navigator;
    init_navigator(&navigator, 0.0, 0.0, 0.0);

    move_forward(&navigator, 100.0);
    turn_left(&navigator, 90.0);
    move_forward(&navigator, 100.0);
    turn_right(&navigator, 90.0);
    move_forward(&navigator, 100.0);
    turn_left(&navigator, 90.0);
    move_forward(&navigator, 100.0);

    print_location(navigator.current_location);

    return 0;
}