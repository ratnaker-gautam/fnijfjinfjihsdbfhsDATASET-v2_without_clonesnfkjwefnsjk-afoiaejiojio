//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define GPS_BAUD_RATE 9600
#define NUM_WAYPOINTS 10

typedef struct {
    double latitude;
    double longitude;
} Waypoint;

Waypoint waypoints[NUM_WAYPOINTS];
int current_waypoint = 0;

void init_gps() {
    // Initialize GPS module here
    printf("Initializing GPS module...\n");
}

void get_initial_location() {
    double latitude, longitude;

    // Get initial location from GPS module here
    printf("Getting initial location...\n");
    scanf("%lf,%lf", &latitude, &longitude);

    waypoints[current_waypoint].latitude = latitude;
    waypoints[current_waypoint].longitude = longitude;
}

void add_waypoint(double latitude, double longitude) {
    if (current_waypoint < NUM_WAYPOINTS) {
        waypoints[current_waypoint].latitude = latitude;
        waypoints[current_waypoint].longitude = longitude;
        current_waypoint++;
    } else {
        printf("Maximum number of waypoints reached!\n");
    }
}

double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371; // Earth radius in kilometers

    double dLat = to_radians(lat2 - lat1);
    double dLon = to_radians(lon2 - lon1);

    double a = sin(dLat / 2) * sin(dLat / 2) + cos(to_radians(lat1)) * cos(to_radians(lat2)) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    double distance = R * c;

    return distance;
}

void navigate_to_next_waypoint() {
    double next_waypoint_latitude, next_waypoint_longitude;

    if (current_waypoint < NUM_WAYPOINTS - 1) {
        next_waypoint_latitude = waypoints[current_waypoint + 1].latitude;
        next_waypoint_longitude = waypoints[current_waypoint + 1].longitude;

        double distance_to_next_waypoint = calculate_distance(waypoints[current_waypoint].latitude, waypoints[current_waypoint].longitude, next_waypoint_latitude, next_waypoint_longitude);

        printf("Distance to next waypoint: %.2f kilometers\n", distance_to_next_waypoint);

        // Navigate to next waypoint here
        printf("Navigating to next waypoint...\n");

        current_waypoint++;
    } else {
        printf("You have reached your final destination!\n");
    }
}

void to_radians(double degrees) {
    const double pi = 3.14159265358979323846;

    return degrees * pi / 180;
}

int main() {
    init_gps();
    get_initial_location();

    add_waypoint(51.5074, -0.1278); // London
    add_waypoint(52.3569, 4.9018); // Brussels
    add_waypoint(6.9241, 52.3593); // Amsterdam

    while (1) {
        navigate_to_next_waypoint();
    }

    return 0;
}