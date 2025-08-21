//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_WAYPOINTS 10
#define MAX_ROUTES 5
#define NAME_LEN 30

typedef struct {
    char name[NAME_LEN];
    float latitude;
    float longitude;
} Waypoint;

typedef struct {
    Waypoint waypoints[MAX_WAYPOINTS];
    int count;
} Route;

void display_menu() {
    printf("\n--- Cyberpunk GPS Navigation ---\n");
    printf("1. Create New Route\n");
    printf("2. Display Routes\n");
    printf("3. Navigate\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

void add_waypoint(Route *route) {
    if (route->count < MAX_WAYPOINTS) {
        printf("Enter waypoint name: ");
        scanf("%s", route->waypoints[route->count].name);
        
        printf("Enter latitude (°N): ");
        scanf("%f", &route->waypoints[route->count].latitude);
        
        printf("Enter longitude (°E): ");
        scanf("%f", &route->waypoints[route->count].longitude);
        
        route->count++;
        printf("Waypoint Added: %s (%f, %f)\n", route->waypoints[route->count - 1].name,
               route->waypoints[route->count - 1].latitude,
               route->waypoints[route->count - 1].longitude);
    } else {
        printf("Maximum waypoints reached.\n");
    }
}

void display_routes(Route *routes, int route_count) {
    if (route_count == 0) {
        printf("No routes available.\n");
        return;
    }
    for (int i = 0; i < route_count; i++) {
        printf("--- Route %d ---\n", i + 1);
        for (int j = 0; j < routes[i].count; j++) {
            printf("Waypoint: %s (%.6f, %.6f)\n", 
                routes[i].waypoints[j].name, 
                routes[i].waypoints[j].latitude, 
                routes[i].waypoints[j].longitude);
        }
        printf("----------------\n");
    }
}

void navigate(Route route) {
    if (route.count == 0) {
        printf("No waypoints to navigate.\n");
        return;
    }

    for (int i = 0; i < route.count; i++) {
        printf("Navigating to %s (%.6f, %.6f)...\n", 
               route.waypoints[i].name, 
               route.waypoints[i].latitude, 
               route.waypoints[i].longitude);
        sleep(2); // Simulate navigation delay
    }
    printf("Reached destination: %s\n", route.waypoints[route.count - 1].name);
}

int main() {
    Route routes[MAX_ROUTES];
    int route_count = 0;
    int choice;

    for (int i = 0; i < MAX_ROUTES; i++) {
        routes[i].count = 0; // Initialize route counters
    }

    while (1) {
        clear_screen();
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (route_count < MAX_ROUTES) {
                    printf("Creating route %d\n", route_count + 1);
                    add_waypoint(&routes[route_count]);
                    while (1) {
                        char more;
                        printf("Add another waypoint? (y/n): ");
                        scanf(" %c", &more);
                        if (more == 'y') {
                            add_waypoint(&routes[route_count]);
                        } else {
                            break;
                        }
                    }
                    route_count++;
                } else {
                    printf("Maximum routes reached.\n");
                }
                break;
                
            case 2:
                display_routes(routes, route_count);
                sleep(2);
                break;
                
            case 3:
                if (route_count > 0) {
                    int route_num;
                    printf("Select route to navigate (1 - %d): ", route_count);
                    scanf("%d", &route_num);
                    if (route_num >= 1 && route_num <= route_count) {
                        navigate(routes[route_num - 1]);
                    } else {
                        printf("Invalid route selection.\n");
                    }
                } else {
                    printf("No routes available for navigation.\n");
                }
                break;
                
            case 4:
                printf("Exiting Cyberpunk GPS Navigation simulation...\n");
                exit(0);
                break;

            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
    return 0;
}