//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265

typedef struct {
    double lat;
    double lon;
} Location;

typedef struct {
    Location current;
    Location destination;
    double speed;
    double heading;
} Car;

void init_car(Car *car, double lat, double lon, double speed, double heading) {
    car->current.lat = lat;
    car->current.lon = lon;
    car->speed = speed;
    car->heading = heading;
}

void update_car(Car *car, double dt) {
    double dx = car->speed * dt * cos(car->heading * PI / 180);
    double dy = car->speed * dt * sin(car->heading * PI / 180);
    car->current.lat += dx;
    car->current.lon += dy;
}

double distance(Location a, Location b) {
    double dx = a.lat - b.lat;
    double dy = a.lon - b.lon;
    return sqrt(dx * dx + dy * dy);
}

double bearing(Location a, Location b) {
    double dx = b.lat - a.lat;
    double dy = b.lon - a.lon;
    return atan2(dy, dx) * 180 / PI;
}

int main() {
    Car car;
    init_car(&car, 40.7127, -74.0059, 0, 0);
    update_car(&car, 1);
    printf("Current location: %.6f, %.6f\n", car.current.lat, car.current.lon);
    printf("Distance to destination: %.2f miles\n", distance(car.current, car.destination));
    printf("Bearing to destination: %.2f degrees\n", bearing(car.current, car.destination));
    return 0;
}