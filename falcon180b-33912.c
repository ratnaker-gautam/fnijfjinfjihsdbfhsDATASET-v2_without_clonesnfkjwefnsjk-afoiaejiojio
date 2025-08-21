//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371.01 // in km
#define PI 3.14159265358979323846

struct point {
    double lat;
    double lon;
};

double deg2rad(double deg) {
    return deg * PI / 180.0;
}

double rad2deg(double rad) {
    return rad * 180.0 / PI;
}

double distance(struct point p1, struct point p2) {
    double dlon = deg2rad(p2.lon - p1.lon);
    double dlat = deg2rad(p2.lat - p1.lat);
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(deg2rad(p1.lat)) * cos(deg2rad(p2.lat)) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c; // in km
}

double bearing(struct point p1, struct point p2) {
    double y = sin(deg2rad(p2.lon - p1.lon)) * cos(deg2rad(p2.lat));
    double x = cos(deg2rad(p1.lat)) * sin(deg2rad(p2.lat)) - sin(deg2rad(p1.lat)) * cos(deg2rad(p2.lat)) * cos(deg2rad(p2.lon - p1.lon));
    double brng = rad2deg(atan2(y, x));
    return brng;
}

void move(struct point *p, double dist, double brng) {
    double lat1 = rad2deg(p->lat);
    double lon1 = rad2deg(p->lon);
    double lat2 = lat1 + dist / EARTH_RADIUS * cos(deg2rad(brng));
    double lon2 = lon1 + dist / EARTH_RADIUS * sin(deg2rad(brng));
    p->lat = lat2;
    p->lon = lon2;
}

int main() {
    struct point p1 = {37.7749, -122.4194}; // San Francisco
    struct point p2 = {40.7128, -74.0060}; // New York
    double dist = distance(p1, p2);
    double brng = bearing(p1, p2);
    printf("Distance: %.2f km\n", dist);
    printf("Bearing: %.2f degrees\n", brng);

    // Move 100 km east
    move(&p1, 100, 90);
    dist = distance(p1, p2);
    brng = bearing(p1, p2);
    printf("Distance: %.2f km\n", dist);
    printf("Bearing: %.2f degrees\n", brng);

    return 0;
}