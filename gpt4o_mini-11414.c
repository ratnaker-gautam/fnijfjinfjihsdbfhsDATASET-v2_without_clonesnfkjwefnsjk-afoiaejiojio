//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

// Constants to define simulation parameters
#define MAX_SPEED 100
#define MAP_WIDTH 100
#define MAP_HEIGHT 100
#define MAX_BATTERY 100

typedef struct {
    int x;
    int y;
    int speed;
    int battery;
    char *name;
} RCVehicle;

void initializeVehicle(RCVehicle *vehicle, const char *name) {
    vehicle->x = MAP_WIDTH / 2;
    vehicle->y = MAP_HEIGHT / 2;
    vehicle->speed = 0;
    vehicle->battery = MAX_BATTERY;
    vehicle->name = strdup(name);
}

void displayStatus(RCVehicle *vehicle) {
    printf("\n=== %s Status ===\n", vehicle->name);
    printf("Position: (%d, %d)\n", vehicle->x, vehicle->y);
    printf("Speed: %d km/h\n", vehicle->speed);
    printf("Battery: %d%%\n", vehicle->battery);
    printf("===================\n");
}

void moveForward(RCVehicle *vehicle) {
    if (vehicle->battery <= 0) {
        printf("Battery is empty! Charge your vehicle.\n");
        return;
    }
    if (vehicle->speed > 0) {
        vehicle->y += vehicle->speed / 10;
        if (vehicle->y > MAP_HEIGHT) vehicle->y = MAP_HEIGHT;
    }
    vehicle->battery -= 1;
}

void moveBackward(RCVehicle *vehicle) {
    if (vehicle->battery <= 0) {
        printf("Battery is empty! Charge your vehicle.\n");
        return;
    }
    if (vehicle->speed > 0) {
        vehicle->y -= vehicle->speed / 10;
        if (vehicle->y < 0) vehicle->y = 0;
    }
    vehicle->battery -= 1;
}

void turnLeft(RCVehicle *vehicle) {
    if (vehicle->battery <= 0) {
        printf("Battery is empty! Charge your vehicle.\n");
        return;
    }
    vehicle->x -= 1;
    if (vehicle->x < 0) vehicle->x = 0;
    vehicle->battery -= 1;
}

void turnRight(RCVehicle *vehicle) {
    if (vehicle->battery <= 0) {
        printf("Battery is empty! Charge your vehicle.\n");
        return;
    }
    vehicle->x += 1;
    if (vehicle->x >= MAP_WIDTH) vehicle->x = MAP_WIDTH - 1;
    vehicle->battery -= 1;
}

void accelerate(RCVehicle *vehicle, int amount) {
    if (amount < 0) {
        vehicle->speed += amount; // Deceleration
        if (vehicle->speed < 0) vehicle->speed = 0;
    } else {
        vehicle->speed += amount;
        if (vehicle->speed > MAX_SPEED) vehicle->speed = MAX_SPEED;
    }
}

void chargeBattery(RCVehicle *vehicle) {
    vehicle->battery = MAX_BATTERY;
    printf("Battery fully charged!\n");
}

void commandLoop(RCVehicle *vehicle) {
    char command[20];
    
    printf("Control your Neon Phantom vehicle! Enter commands (move, left, right, accelerate, decelerate, charge, status, exit):\n");

    while (1) {
        printf("> ");
        scanf("%s", command);
        
        if (strcmp(command, "move") == 0) {
            moveForward(vehicle);
        } else if (strcmp(command, "back") == 0) {
            moveBackward(vehicle);
        } else if (strcmp(command, "left") == 0) {
            turnLeft(vehicle);
        } else if (strcmp(command, "right") == 0) {
            turnRight(vehicle);
        } else if (strcmp(command, "accelerate") == 0) {
            int amount;
            printf("Enter acceleration amount: ");
            scanf("%d", &amount);
            accelerate(vehicle, amount);
        } else if (strcmp(command, "decelerate") == 0) {
            int amount;
            printf("Enter deceleration amount: ");
            scanf("%d", &amount);
            accelerate(vehicle, -amount);
        } else if (strcmp(command, "charge") == 0) {
            chargeBattery(vehicle);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(vehicle);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation. Goodbye, user.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
        usleep(500000); // Simulate a slight delay for realism
    }
}

int main() {
    RCVehicle myVehicle;
    initializeVehicle(&myVehicle, "Neon Phantom");

    commandLoop(&myVehicle);

    free(myVehicle.name);
    return 0;
}