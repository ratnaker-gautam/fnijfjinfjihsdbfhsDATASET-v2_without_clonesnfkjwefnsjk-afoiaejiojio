//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in kilometers
#define EARTH_RADIUS 6371

// Define the GPS accuracy in meters
#define GPS_ACCURACY 10

// Define the maximum speed in kilometers per hour
#define MAX_SPEED 120

// Define the time interval in seconds
#define TIME_INTERVAL 1

// Define the number of waypoints
#define NUM_WAYPOINTS 10

// Define the waypoint struct
typedef struct waypoint {
    double latitude;
    double longitude;
} waypoint;

// Define the GPS struct
typedef struct gps {
    double latitude;
    double longitude;
    double speed;
    double heading;
} gps;

// Define the car struct
typedef struct car {
    gps gps;
    waypoint *waypoints;
    int current_waypoint;
} car;

// Initialize the GPS
void init_gps(gps *gps) {
    // Set the initial latitude and longitude
    gps->latitude = 0;
    gps->longitude = 0;

    // Set the initial speed and heading
    gps->speed = 0;
    gps->heading = 0;
}

// Initialize the car
void init_car(car *car) {
    // Initialize the GPS
    init_gps(&car->gps);

    // Allocate memory for the waypoints
    car->waypoints = malloc(sizeof(waypoint) * NUM_WAYPOINTS);

    // Set the initial waypoint
    car->current_waypoint = 0;
}

// Update the GPS
void update_gps(gps *gps) {
    // Add a random error to the latitude and longitude
    gps->latitude += (rand() % (2 * GPS_ACCURACY)) - GPS_ACCURACY;
    gps->longitude += (rand() % (2 * GPS_ACCURACY)) - GPS_ACCURACY;

    // Add a random error to the speed
    gps->speed += (rand() % (2 * MAX_SPEED)) - MAX_SPEED;

    // Add a random error to the heading
    gps->heading += (rand() % (2 * 180)) - 180;
}

// Update the car
void update_car(car *car) {
    // Update the GPS
    update_gps(&car->gps);

    // Calculate the distance to the next waypoint
    double distance = sqrt(pow(car->gps.latitude - car->waypoints[car->current_waypoint].latitude, 2) + pow(car->gps.longitude - car->waypoints[car->current_waypoint].longitude, 2)) * EARTH_RADIUS;

    // If the car is close enough to the next waypoint, advance to the next waypoint
    if (distance < GPS_ACCURACY) {
        car->current_waypoint++;

        // If the car has reached the last waypoint, stop the car
        if (car->current_waypoint == NUM_WAYPOINTS) {
            car->gps.speed = 0;
        }
    }

    // Calculate the new latitude and longitude
    car->gps.latitude += car->gps.speed * TIME_INTERVAL * cos(car->gps.heading * M_PI / 180) / EARTH_RADIUS;
    car->gps.longitude += car->gps.speed * TIME_INTERVAL * sin(car->gps.heading * M_PI / 180) / (EARTH_RADIUS * cos(car->gps.latitude * M_PI / 180));
}

// Draw the map
void draw_map(car *car) {
    // Clear the screen
    system("clear");

    // Draw the car
    printf("X");

    // Draw the waypoints
    for (int i = 0; i < NUM_WAYPOINTS; i++) {
        printf("O");
    }

    // Draw the current waypoint
    printf("C");
}

// Main function
int main() {
    // Initialize the car
    car car;
    init_car(&car);

    // Set the waypoints
    car.waypoints[0].latitude = 0;
    car.waypoints[0].longitude = 0;
    car.waypoints[1].latitude = 1;
    car.waypoints[1].longitude = 0;
    car.waypoints[2].latitude = 2;
    car.waypoints[2].longitude = 0;
    car.waypoints[3].latitude = 3;
    car.waypoints[3].longitude = 0;
    car.waypoints[4].latitude = 4;
    car.waypoints[4].longitude = 0;
    car.waypoints[5].latitude = 5;
    car.waypoints[5].longitude = 0;
    car.waypoints[6].latitude = 6;
    car.waypoints[6].longitude = 0;
    car.waypoints[7].latitude = 7;
    car.waypoints[7].longitude = 0;
    car.waypoints[8].latitude = 8;
    car.waypoints[8].longitude = 0;
    car.waypoints[9].latitude = 9;
    car.waypoints[9].longitude = 0;

    // Main loop
    while (1) {
        // Update the car
        update_car(&car);

        // Draw the map
        draw_map(&car);

        // Sleep for a short time
        usleep(100000);
    }

    return 0;
}