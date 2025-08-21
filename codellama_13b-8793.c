//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: optimized
/*
 * GPS Navigation Simulation Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_WAYPOINTS 100
#define MAX_SPEED 50
#define MAX_TURN 10

typedef struct {
    double lat;
    double lon;
} waypoint_t;

typedef struct {
    waypoint_t waypoints[MAX_WAYPOINTS];
    int num_waypoints;
} route_t;

typedef struct {
    double lat;
    double lon;
    double speed;
    double heading;
} vehicle_t;

void generate_route(route_t* route, int num_waypoints) {
    for (int i = 0; i < num_waypoints; i++) {
        route->waypoints[i].lat = (double)rand() / RAND_MAX * 100 - 50;
        route->waypoints[i].lon = (double)rand() / RAND_MAX * 100 - 50;
    }
    route->num_waypoints = num_waypoints;
}

void simulate_vehicle(vehicle_t* vehicle, route_t* route, double* distance, double* time) {
    double x = vehicle->lat;
    double y = vehicle->lon;
    double heading = vehicle->heading;
    double speed = vehicle->speed;
    double distance_traveled = 0;
    double time_traveled = 0;

    for (int i = 0; i < route->num_waypoints; i++) {
        double dx = route->waypoints[i].lat - x;
        double dy = route->waypoints[i].lon - y;
        double distance_to_waypoint = sqrt(dx * dx + dy * dy);
        double time_to_waypoint = distance_to_waypoint / speed;

        x += dx / distance_to_waypoint * speed * time_to_waypoint;
        y += dy / distance_to_waypoint * speed * time_to_waypoint;
        heading = atan2(dy, dx);

        distance_traveled += distance_to_waypoint;
        time_traveled += time_to_waypoint;
    }

    *distance = distance_traveled;
    *time = time_traveled;
}

int main() {
    srand(time(NULL));

    route_t route;
    generate_route(&route, 10);

    vehicle_t vehicle;
    vehicle.lat = 0;
    vehicle.lon = 0;
    vehicle.speed = 50;
    vehicle.heading = 0;

    double distance;
    double time;
    simulate_vehicle(&vehicle, &route, &distance, &time);

    printf("Distance traveled: %.2f km\n", distance);
    printf("Time taken: %.2f hours\n", time);

    return 0;
}