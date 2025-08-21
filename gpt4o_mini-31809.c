//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int speed; // speed in km/h
    int distance; // distance traveled in meters
    char direction; // 'N', 'S', 'E', 'W'
} RC_Vehicle;

RC_Vehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;

void addVehicle(const char *name) {
    if (vehicle_count >= MAX_VEHICLES) {
        printf("Max vehicle limit reached!\n");
        return;
    }
    
    strncpy(vehicles[vehicle_count].name, name, MAX_NAME_LEN);
    vehicles[vehicle_count].speed = 0;
    vehicles[vehicle_count].distance = 0;
    vehicles[vehicle_count].direction = 'N'; // Default direction is North
    vehicle_count++;
    printf("Vehicle '%s' added!\n", name);
}

void setSpeed(int index, int speed) {
    if (index < 0 || index >= vehicle_count) {
        printf("Invalid vehicle index!\n");
        return;
    }
    
    vehicles[index].speed = speed;
    printf("Speed of '%s' set to %d km/h\n", vehicles[index].name, speed);
}

void changeDirection(int index, char direction) {
    if (index < 0 || index >= vehicle_count) {
        printf("Invalid vehicle index!\n");
        return;
    }
    
    if (direction == 'N' || direction == 'S' || direction == 'E' || direction == 'W') {
        vehicles[index].direction = direction;
        printf("Direction of '%s' changed to %c\n", vehicles[index].name, direction);
    } else {
        printf("Invalid direction!\n");
    }
}

void moveVehicle(int index, int time) {
    if (index < 0 || index >= vehicle_count) {
        printf("Invalid vehicle index!\n");
        return;
    }
    
    int distance_traveled = vehicles[index].speed * time * 1000 / 3600; // speed in m/s * time in seconds
    vehicles[index].distance += distance_traveled;
    printf("'%s' moved %d meters to the %c\n", vehicles[index].name, distance_traveled, vehicles[index].direction);
}

void displayStatus() {
    printf("\n--- RC Vehicle Status ---\n");
    for (int i = 0; i < vehicle_count; i++) {
        printf("Name: %s, Speed: %d km/h, Distance: %d m, Direction: %c\n",
               vehicles[i].name, vehicles[i].speed, vehicles[i].distance, vehicles[i].direction);
    }
}

int main() {
    printf("Welcome to the RC Vehicle Simulator!\n");

    // Add vehicles
    addVehicle("Rover");
    addVehicle("Speedster");
    
    // Set speeds and directions
    setSpeed(0, 20); // Rover speed to 20 km/h
    setSpeed(1, 30); // Speedster speed to 30 km/h
    
    changeDirection(0, 'E'); // Rover to East
    changeDirection(1, 'N'); // Speedster to North
    
    // Move vehicles
    moveVehicle(0, 180); // Rover moves for 180 seconds
    moveVehicle(1, 90); // Speedster moves for 90 seconds

    // Display current status
    displayStatus();
    
    // Moving some more for demonstration
    printf("\nMoving vehicles again...\n");
    moveVehicle(0, 60); // Rover moves for another 60 seconds
    moveVehicle(1, 120); // Speedster moves for another 120 seconds

    // Final status display
    displayStatus();
    
    printf("Thank you for using the RC Vehicle Simulator!\n");
    return 0;
}