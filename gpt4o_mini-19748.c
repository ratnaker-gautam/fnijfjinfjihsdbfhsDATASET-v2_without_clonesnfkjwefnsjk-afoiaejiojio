//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    double total_distance;
} GPS_Satellite;

void initializeGPS(GPS_Satellite *satellite) {
    satellite->position.x = 0;
    satellite->position.y = 0;
    satellite->total_distance = 0.0;
}

double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

char* directionTo(Point p1, Point p2) {
    if (p2.x > p1.x) return "East";
    else if (p2.x < p1.x) return "West";
    
    if (p2.y > p1.y) return "North";
    else if (p2.y < p1.y) return "South";
    
    return "No movement";
}

void updatePosition(GPS_Satellite *satellite, Point new_position) {
    double distance = calculateDistance(satellite->position, new_position);
    satellite->total_distance += distance;
    satellite->position = new_position;
}

void displayCurrentStatus(GPS_Satellite *satellite) {
    printf("Current Position: (%d, %d)\n", satellite->position.x, satellite->position.y);
    printf("Total Distance Traveled: %.2f units\n", satellite->total_distance);
}

void moveNorth(GPS_Satellite *satellite) {
    Point new_position = {satellite->position.x, satellite->position.y + 1};
    updatePosition(satellite, new_position);
}

void moveSouth(GPS_Satellite *satellite) {
    Point new_position = {satellite->position.x, satellite->position.y - 1};
    updatePosition(satellite, new_position);
}

void moveEast(GPS_Satellite *satellite) {
    Point new_position = {satellite->position.x + 1, satellite->position.y};
    updatePosition(satellite, new_position);
}

void moveWest(GPS_Satellite *satellite) {
    Point new_position = {satellite->position.x - 1, satellite->position.y};
    updatePosition(satellite, new_position);
}

int main() {
    GPS_Satellite satellite;
    initializeGPS(&satellite);
    
    printf("Welcome to the GPS Navigation Simulation!\n");
    
    char command;
    while (1) {
        displayCurrentStatus(&satellite);
        printf("Enter movement command (N: North, S: South, E: East, W: West, Q: Quit): ");
        scanf(" %c", &command);
        
        switch (command) {
            case 'N':
            case 'n':
                moveNorth(&satellite);
                break;
            case 'S':
            case 's':
                moveSouth(&satellite);
                break;
            case 'E':
            case 'e':
                moveEast(&satellite);
                break;
            case 'W':
            case 'w':
                moveWest(&satellite);
                break;
            case 'Q':
            case 'q':
                printf("Exiting the simulation.\n");
                return 0;
            default:
                printf("Invalid command! Please enter N, S, E, W or Q.\n");
        }
        
        // Display direction of movement
        Point previous_position = satellite.position;
        if (command == 'N' || command == 'n') {
            printf("Moving North from (%d, %d) to ", previous_position.x, previous_position.y);
            printf("(%d, %d)\n", satellite.position.x, satellite.position.y + 1);
        } else if (command == 'S' || command == 's') {
            printf("Moving South from (%d, %d) to ", previous_position.x, previous_position.y);
            printf("(%d, %d)\n", satellite.position.x, satellite.position.y - 1);
        } else if (command == 'E' || command == 'e') {
            printf("Moving East from (%d, %d) to ", previous_position.x, previous_position.y);
            printf("(%d, %d)\n", satellite.position.x + 1, satellite.position.y);
        } else if (command == 'W' || command == 'w') {
            printf("Moving West from (%d, %d) to ", previous_position.x, previous_position.y);
            printf("(%d, %d)\n", satellite.position.x - 1, satellite.position.y);
        }
    }
    
    return 0;
}