//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_WAYPOINTS 10
#define EARTH_RADIUS 6371.0 // in kilometers

typedef struct {
    double latitude;
    double longitude;
    char* name;
} Waypoint;

Waypoint generate_waypoint(int index) {
    Waypoint wp;
    wp.latitude = (rand() % 1800 - 900) / 10.0; // latitude between -90 and 90
    wp.longitude = (rand() % 3600 - 1800) / 10.0; // longitude between -180 and 180
    
    // Create a name for the waypoint in a surrealist manner
    char* names[] = {"Whimsical Cloud", "Melancholy River", "Eclipsed Clock", "Dancing Shadow", "Floating Thought",
                     "Illusive Dream", "Ephemeral Sunset", "Twinkling Memory", "Resonating Silence", "Fractured Reality"};
    wp.name = names[index];
    
    return wp;
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double d_lat = (lat2 - lat1) * M_PI / 180.0;
    double d_lon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a = sin(d_lat / 2) * sin(d_lat / 2) +
               cos(lat1) * cos(lat2) * 
               sin(d_lon / 2) * sin(d_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return EARTH_RADIUS * c; // Distance in kilometers
}

void display_navigation_prompt(Waypoint* waypoints, int total) {
    printf("Your surreal journey begins here:\n\n");
    
    for (int i = 0; i < total; i++) {
        printf("Waypoint %d: %s\n", i + 1, waypoints[i].name);
        printf("Coordinate: (%f, %f)\n\n", waypoints[i].latitude, waypoints[i].longitude);
    }
    printf("Choose your destination by entering a number from 1 to %d:\n", total);
}

void simulate_navigation(Waypoint* waypoints, int total) {
    int choice;
    while (1) {
        printf("Enter your choice (or 0 to exit): ");
        scanf("%d", &choice);
        if (choice == 0) {
            printf("Your surrealistic journey concludes. Farewell!\n");
            break;
        }
        
        if (choice < 1 || choice > total) {
            printf("Ah, the number is lost in the labyrinth of chance!\n");
            continue;
        }
        
        Waypoint destination = waypoints[choice - 1];
        printf("Navigating to: %s...\n", destination.name);
        
        // Generate a random current location
        Waypoint current_location = generate_waypoint(rand() % NUM_WAYPOINTS);
        double distance = haversine(current_location.latitude, current_location.longitude, 
                                     destination.latitude, destination.longitude);
        
        printf("From (%f, %f) to (%f, %f)\n", current_location.latitude, current_location.longitude, 
               destination.latitude, destination.longitude);
        printf("Distance to %s is approximately %.2f km.\n\n", destination.name, distance);
    }
}

int main() {
    srand(time(NULL));

    Waypoint waypoints[NUM_WAYPOINTS];
    for (int i = 0; i < NUM_WAYPOINTS; i++) {
        waypoints[i] = generate_waypoint(i);
    }

    display_navigation_prompt(waypoints, NUM_WAYPOINTS);
    simulate_navigation(waypoints, NUM_WAYPOINTS);
    
    return 0;
}