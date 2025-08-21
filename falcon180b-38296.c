//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <limits.h>

#define PI 3.14159265358979323846
#define R 6371.0
#define DEG2RAD 0.01745329251994329576923690768489
#define RAD2DEG 57.295779513082320876798154814105

typedef struct {
    double lat;
    double lon;
} gps_data_t;

gps_data_t gps_data;

void init_gps_data() {
    gps_data.lat = 37.7749;
    gps_data.lon = -122.4194;
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1 * DEG2RAD) * cos(lat2 * DEG2RAD) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = R * c;
    return distance;
}

void simulate_gps() {
    init_gps_data();
    printf("GPS Simulation\n");
    printf("Initial position: %.6f, %.6f\n", gps_data.lat, gps_data.lon);
    while (1) {
        double rand_lat = (double)rand() / RAND_MAX * 180 - 90;
        double rand_lon = (double)rand() / RAND_MAX * 360 - 180;
        double distance_moved = distance(gps_data.lat, gps_data.lon, rand_lat, rand_lon);
        printf("Moved %.6f meters\n", distance_moved);
        gps_data.lat = rand_lat;
        gps_data.lon = rand_lon;
        sleep(1);
    }
}

int main() {
    srand(time(NULL));
    simulate_gps();
    return 0;
}