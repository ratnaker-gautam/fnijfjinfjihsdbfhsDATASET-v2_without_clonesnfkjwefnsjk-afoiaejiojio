//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0
#define DEG_TO_RAD (PI/180.0)

typedef struct {
    double lat;
    double lon;
} gps_location;

void init_gps(gps_location *gps) {
    gps->lat = 0.0;
    gps->lon = 0.0;
}

void print_gps(gps_location gps) {
    printf("Latitude: %.6f\n", gps.lat);
    printf("Longitude: %.6f\n", gps.lon);
}

void get_distance(gps_location p1, gps_location p2, double *distance) {
    double dlat = p2.lat - p1.lat;
    double dlon = p2.lon - p1.lon;
    double a = sin(dlat/2) * sin(dlat/2) + cos(p1.lat*DEG_TO_RAD) * cos(p2.lat*DEG_TO_RAD) * sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    double r = EARTH_RADIUS * c;
    *distance = r;
}

int main() {
    srand(time(NULL));
    gps_location gps1, gps2;
    init_gps(&gps1);
    init_gps(&gps2);
    int choice;
    do {
        printf("GPS Navigation Simulation\n");
        printf("1. Enter GPS coordinates\n");
        printf("2. Get distance between two points\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Enter latitude for GPS 1: ");
                scanf("%lf", &gps1.lat);
                printf("Enter longitude for GPS 1: ");
                scanf("%lf", &gps1.lon);
                printf("Enter latitude for GPS 2: ");
                scanf("%lf", &gps2.lat);
                printf("Enter longitude for GPS 2: ");
                scanf("%lf", &gps2.lon);
                break;
            case 2:
                double distance;
                get_distance(gps1, gps2, &distance);
                printf("Distance between the two points: %.2f km\n", distance);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while(1);
    return 0;
}