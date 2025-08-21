//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01
#define EARTH_CIRCUMFERENCE 40075016.69

struct point {
    double latitude;
    double longitude;
};

void calculate_distance(struct point p1, struct point p2, double *distance) {
    *distance = sqrt(pow(p1.latitude - p2.latitude, 2) + pow(p1.longitude - p2.longitude, 2));
}

void calculate_bearing(struct point p1, struct point p2, double *bearing) {
    double dlon = p2.longitude - p1.longitude;
    double y = sin(dlon) * cos(p2.latitude);
    double x = cos(p1.latitude) * sin(p2.latitude) - sin(p1.latitude) * cos(p2.latitude) * cos(dlon);
    double brng = atan2(y, x);
    *bearing = (brng * 180.0 / PI) - 90.0;
    if (*bearing < 0) {
        *bearing += 360;
    }
}

void gps_navigation(struct point start_point, struct point end_point, int *time_taken, double *distance_travelled, double *average_speed) {
    time_t start_time, end_time;
    double distance, speed;
    int time_diff;

    start_time = time(NULL);
    calculate_distance(start_point, end_point, &distance);
    calculate_bearing(start_point, end_point, &speed);

    end_time = time(NULL);
    time_diff = end_time - start_time;

    *time_taken = time_diff;
    *distance_travelled = distance;
    *average_speed = speed;
}

int main() {
    struct point start_point, end_point;
    int time_taken;
    double distance_travelled, average_speed;

    printf("Enter the latitude and longitude of the starting point:\n");
    scanf("%lf %lf", &start_point.latitude, &start_point.longitude);

    printf("Enter the latitude and longitude of the destination:\n");
    scanf("%lf %lf", &end_point.latitude, &end_point.longitude);

    gps_navigation(start_point, end_point, &time_taken, &distance_travelled, &average_speed);

    printf("Time taken for the journey: %d seconds\n", time_taken);
    printf("Distance travelled: %.2lf km\n", distance_travelled / 1000);
    printf("Average speed: %.2lf km/h\n", average_speed * 3.6);

    return 0;
}