//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct point {
    double x;
    double y;
};

struct waypoint {
    struct point location;
    int index;
};

void calculate_distance(struct point a, struct point b, double *distance) {
    *distance = sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void calculate_bearing(struct point a, struct point b, double *bearing) {
    double lat1 = a.y * PI / 180;
    double lat2 = b.y * PI / 180;
    double dlon = b.x - a.x;
    double y = sin(dlon) * cos(lat2);
    double x = cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(dlon);
    double brng = atan2(y, x);
    *bearing = brng * 180 / PI;
}

int main() {
    int num_waypoints;
    printf("Enter the number of waypoints: ");
    scanf("%d", &num_waypoints);

    struct waypoint waypoints[num_waypoints];
    for (int i = 0; i < num_waypoints; i++) {
        printf("Enter the coordinates for waypoint %d (latitude, longitude): ", i + 1);
        scanf("%lf %lf", &waypoints[i].location.x, &waypoints[i].location.y);
        waypoints[i].index = i;
    }

    int start_index, end_index;
    printf("Enter the start and end waypoint indices (1-%d): ", num_waypoints);
    scanf("%d %d", &start_index, &end_index);

    double distance, bearing;
    calculate_distance(waypoints[start_index - 1].location, waypoints[end_index - 1].location, &distance);
    calculate_bearing(waypoints[start_index - 1].location, waypoints[end_index - 1].location, &bearing);

    printf("The distance between waypoint %d and waypoint %d is %.2lf units.\n", start_index, end_index, distance);
    printf("The bearing from waypoint %d to waypoint %d is %.2lf degrees.\n", start_index, end_index, bearing);

    return 0;
}