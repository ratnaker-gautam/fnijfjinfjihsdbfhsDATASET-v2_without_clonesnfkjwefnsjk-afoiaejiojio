//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the maximum speed of the vehicle
#define MAX_SPEED 100 // km/h

// Define the maximum distance between two points
#define MAX_DISTANCE 100000 // meters

// Define the maximum number of waypoints
#define MAX_WAYPOINTS 100

// Define the data structure for a waypoint
typedef struct Waypoint {
    double latitude;
    double longitude;
} Waypoint;

// Define the data structure for a route
typedef struct Route {
    int num_waypoints;
    Waypoint waypoints[MAX_WAYPOINTS];
} Route;

// Define the data structure for a vehicle
typedef struct Vehicle {
    double latitude;
    double longitude;
    double speed;
    double heading;
} Vehicle;

// Create a new waypoint
Waypoint create_waypoint(double latitude, double longitude) {
    Waypoint waypoint;
    waypoint.latitude = latitude;
    waypoint.longitude = longitude;
    return waypoint;
}

// Create a new route
Route create_route(int num_waypoints, Waypoint waypoints[]) {
    Route route;
    route.num_waypoints = num_waypoints;
    for (int i = 0; i < num_waypoints; i++) {
        route.waypoints[i] = waypoints[i];
    }
    return route;
}

// Create a new vehicle
Vehicle create_vehicle(double latitude, double longitude, double speed, double heading) {
    Vehicle vehicle;
    vehicle.latitude = latitude;
    vehicle.longitude = longitude;
    vehicle.speed = speed;
    vehicle.heading = heading;
    return vehicle;
}

// Calculate the distance between two waypoints
double distance_between_waypoints(Waypoint waypoint1, Waypoint waypoint2) {
    // Convert the latitudes and longitudes to radians
    double lat1 = waypoint1.latitude * M_PI / 180;
    double lon1 = waypoint1.longitude * M_PI / 180;
    double lat2 = waypoint2.latitude * M_PI / 180;
    double lon2 = waypoint2.longitude * M_PI / 180;

    // Calculate the difference between the latitudes and longitudes
    double d_lat = lat2 - lat1;
    double d_lon = lon2 - lon1;

    // Calculate the distance using the Haversine formula
    double a = pow(sin(d_lat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(d_lon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = 6371 * c; // in kilometers

    return distance;
}

// Calculate the bearing between two waypoints
double bearing_between_waypoints(Waypoint waypoint1, Waypoint waypoint2) {
    // Convert the latitudes and longitudes to radians
    double lat1 = waypoint1.latitude * M_PI / 180;
    double lon1 = waypoint1.longitude * M_PI / 180;
    double lat2 = waypoint2.latitude * M_PI / 180;
    double lon2 = waypoint2.longitude * M_PI / 180;

    // Calculate the difference between the latitudes and longitudes
    double d_lat = lat2 - lat1;
    double d_lon = lon2 - lon1;

    // Calculate the bearing using the arctangent function
    double bearing = atan2(d_lon, d_lat) * 180 / M_PI; // in degrees

    return bearing;
}

// Update the vehicle's position
void update_vehicle_position(Vehicle *vehicle, Route route, double time_step) {
    // Get the current waypoint
    int current_waypoint = 0;
    while (current_waypoint < route.num_waypoints - 1 && vehicle->latitude < route.waypoints[current_waypoint + 1].latitude) {
        current_waypoint++;
    }

    // Calculate the distance to the next waypoint
    double distance_to_next_waypoint = distance_between_waypoints(route.waypoints[current_waypoint], route.waypoints[current_waypoint + 1]);

    // Calculate the time to the next waypoint
    double time_to_next_waypoint = distance_to_next_waypoint / vehicle->speed;

    // Calculate the bearing to the next waypoint
    double bearing_to_next_waypoint = bearing_between_waypoints(route.waypoints[current_waypoint], route.waypoints[current_waypoint + 1]);

    // Update the vehicle's position
    if (time_to_next_waypoint > time_step) {
        // Move the vehicle along the current bearing
        vehicle->latitude += vehicle->speed * time_step * cos(bearing_to_next_waypoint * M_PI / 180);
        vehicle->longitude += vehicle->speed * time_step * sin(bearing_to_next_waypoint * M_PI / 180);
    } else {
        // Move the vehicle to the next waypoint
        vehicle->latitude = route.waypoints[current_waypoint + 1].latitude;
        vehicle->longitude = route.waypoints[current_waypoint + 1].longitude;

        // Update the current waypoint
        current_waypoint++;

        // Calculate the bearing to the next waypoint
        if (current_waypoint < route.num_waypoints - 1) {
            bearing_to_next_waypoint = bearing_between_waypoints(route.waypoints[current_waypoint], route.waypoints[current_waypoint + 1]);
        }
    }
}

// Display the vehicle's position
void display_vehicle_position(Vehicle vehicle) {
    printf("Vehicle position: latitude = %.6f, longitude = %.6f\n", vehicle.latitude, vehicle.longitude);
}

// Main function
int main() {
    // Create a new route
    Route route = create_route(3, (Waypoint[]) {
        create_waypoint(40.7127, -74.0059), // New York City
        create_waypoint(37.7749, -122.4194), // San Francisco
        create_waypoint(34.0522, -118.2437), // Los Angeles
    });

    // Create a new vehicle
    Vehicle vehicle = create_vehicle(40.7127, -74.0059, 0, 0);

    // Display the initial vehicle position
    display_vehicle_position(vehicle);

    // Update the vehicle's position every second for 10 seconds
    for (int i = 0; i < 10; i++) {
        // Update the vehicle's position
        update_vehicle_position(&vehicle, route, 1);

        // Display the vehicle's position
        display_vehicle_position(vehicle);
    }

    return 0;
}