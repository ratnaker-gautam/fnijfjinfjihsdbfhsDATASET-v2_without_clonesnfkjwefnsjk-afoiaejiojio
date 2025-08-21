//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define PI 3.14159265
#define MAX_SPEED 10.0
#define MIN_SPEED 0.0
#define TURN_SPEED 15.0

typedef struct {
    float x;
    float y;
    float speed;
    float direction; // in degrees, 0 degrees points to the right (positive x direction)
} Vehicle;

void initializeVehicle(Vehicle *v) {
    v->x = 0.0;
    v->y = 0.0;
    v->speed = 0.0;
    v->direction = 0.0;
}

void updatePosition(Vehicle *v) {
    v->x += v->speed * cos(v->direction * PI / 180);
    v->y += v->speed * sin(v->direction * PI / 180);
}

void accelerate(Vehicle *v, float amount) {
    v->speed += amount;
    if (v->speed > MAX_SPEED) {
        v->speed = MAX_SPEED;
    } else if (v->speed < MIN_SPEED) {
        v->speed = MIN_SPEED;
    }
}

void turn(Vehicle *v, float angle) {
    v->direction += angle;
    if (v->direction >= 360.0) {
        v->direction -= 360.0;
    } else if (v->direction < 0.0) {
        v->direction += 360.0;
    }
}

void printStatus(const Vehicle *v) {
    printf("Vehicle position: (%.2f, %.2f)\n", v->x, v->y);
    printf("Vehicle speed: %.2f\n", v->speed);
    printf("Vehicle direction: %.2f°\n", v->direction);
}

int main() {
    Vehicle rc_vehicle;
    char command[20];
    float amount;

    initializeVehicle(&rc_vehicle);

    printf("Welcome to the RC Vehicle Simulation!\n");
    printf("Commands: 'accelerate <amount>', 'turn <angle>', 'status', 'quit'\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);

        // Remove newline character from the command
        command[strcspn(command, "\n")] = 0;

        if (strncmp(command, "accelerate", 10) == 0) {
            sscanf(command + 11, "%f", &amount);
            accelerate(&rc_vehicle, amount);
        } else if (strncmp(command, "turn", 4) == 0) {
            sscanf(command + 5, "%f", &amount);
            turn(&rc_vehicle, amount);
        } else if (strncmp(command, "status", 6) == 0) {
            printStatus(&rc_vehicle);
        } else if (strncmp(command, "quit", 4) == 0) {
            printf("Exiting simulation...\n");
            break;
        } else {
            printf("Unknown command.\n");
        }

        updatePosition(&rc_vehicle);
        usleep(500000); // Simulate a time delay for each update cycle
    }

    return 0;
}