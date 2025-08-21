//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define drone state
typedef struct {
    int altitude; // Altitude in meters
    int speed;    // Speed in m/s
    int battery;  // Battery level in percentage
    int isFlying; // Is the drone currently flying? 0 = no, 1 = yes
} Drone;

// Function prototypes
void takeoff(Drone* drone);
void land(Drone* drone);
void accelerate(Drone* drone, int increment);
void decelerate(Drone* drone, int decrement);
void display_status(const Drone* drone);
void recharge_battery(Drone* drone);
void command_drone(Drone* drone);

int main() {
    Drone myDrone = {0, 0, 100, 0}; // Initialize drone with default values
    command_drone(&myDrone);
    return 0;
}

void command_drone(Drone* drone) {
    char command[20];
    
    while (1) {
        printf("\nEnter a command (takeoff, land, accelerate <value>, decelerate <value>, status, recharge, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "takeoff") == 0) {
            takeoff(drone);
        } else if (strcmp(command, "land") == 0) {
            land(drone);
        } else if (strncmp(command, "accelerate", 10) == 0) {
            int increment = atoi(command + 11);
            accelerate(drone, increment);
        } else if (strncmp(command, "decelerate", 10) == 0) {
            int decrement = atoi(command + 11);
            decelerate(drone, decrement);
        } else if (strcmp(command, "status") == 0) {
            display_status(drone);
        } else if (strcmp(command, "recharge") == 0) {
            recharge_battery(drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the drone control program.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

void takeoff(Drone* drone) {
    if (drone->isFlying) {
        printf("Drone is already flying!\n");
    } else {
        drone->isFlying = 1;
        drone->altitude = 10; // Default takeoff altitude
        drone->speed = 5;     // Default takeoff speed
        drone->battery -= 5;  // Consume some battery during takeoff
        printf("Drone has taken off to an altitude of %d meters.\n", drone->altitude);
    }
}

void land(Drone* drone) {
    if (!drone->isFlying) {
        printf("Drone is already on the ground!\n");
    } else {
        drone->isFlying = 0;
        drone->altitude = 0; // Set altitude to zero upon landing
        printf("Drone has landed safely.\n");
    }
}

void accelerate(Drone* drone, int increment) {
    if (drone->isFlying) {
        drone->speed += increment;
        if (drone->speed < 0) drone->speed = 0; // Ensure speed is not negative
        printf("Drone accelerated. Current speed: %d m/s\n", drone->speed);
    } else {
        printf("Drone must be flying to accelerate.\n");
    }
}

void decelerate(Drone* drone, int decrement) {
    if (drone->isFlying) {
        drone->speed -= decrement;
        if (drone->speed < 0) drone->speed = 0; // Ensure speed is not negative
        printf("Drone decelerated. Current speed: %d m/s\n", drone->speed);
    } else {
        printf("Drone must be flying to decelerate.\n");
    }
}

void display_status(const Drone* drone) {
    printf("Drone Status:\n");
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Speed: %d m/s\n", drone->speed);
    printf("Battery Level: %d%%\n", drone->battery);
    printf("Status: %s\n", drone->isFlying ? "Flying" : "On ground");
}

void recharge_battery(Drone* drone) {
    drone->battery = 100; // Recharge battery to full
    printf("Drone battery recharged to 100%%.\n");
}