//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Simulated environment dimensions
#define ENVIRONMENT_WIDTH 100
#define ENVIRONMENT_HEIGHT 100

// Vehicle specifications
#define VEHICLE_LENGTH 10
#define VEHICLE_WIDTH 5
#define VEHICLE_MAX_SPEED 5

// Remote control commands
#define CMD_FORWARD 'W'
#define CMD_BACKWARD 'S'
#define CMD_LEFT 'A'
#define CMD_RIGHT 'D'
#define CMD_STOP 'X'

// Vehicle state
typedef struct {
    int x;
    int y;
    int heading; // 0=north, 1=east, 2=south, 3=west
    int speed;
} Vehicle;

// Environment map
char environment[ENVIRONMENT_WIDTH][ENVIRONMENT_HEIGHT];

// Initialize environment map
void init_environment() {
    for (int i = 0; i < ENVIRONMENT_WIDTH; i++) {
        for (int j = 0; j < ENVIRONMENT_HEIGHT; j++) {
            environment[i][j] = ' ';
        }
    }
}

// Initialize vehicle state
void init_vehicle(Vehicle *vehicle) {
    vehicle->x = ENVIRONMENT_WIDTH / 2;
    vehicle->y = ENVIRONMENT_HEIGHT / 2;
    vehicle->heading = 0;
    vehicle->speed = 0;
}

// Draw environment and vehicle
void draw_scene(Vehicle *vehicle) {
    // Clear screen
    printf("\033[2J");

    // Draw environment
    for (int i = 0; i < ENVIRONMENT_WIDTH; i++) {
        for (int j = 0; j < ENVIRONMENT_HEIGHT; j++) {
            printf("%c", environment[i][j]);
        }
        printf("\n");
    }

    // Draw vehicle
    int x1 = vehicle->x - VEHICLE_LENGTH / 2;
    int y1 = vehicle->y - VEHICLE_WIDTH / 2;
    int x2 = vehicle->x + VEHICLE_LENGTH / 2;
    int y2 = vehicle->y + VEHICLE_WIDTH / 2;

    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            environment[i][j] = '#';
        }
    }

    // Update screen
    fflush(stdout);
}

// Handle remote control commands
void handle_commands(Vehicle *vehicle) {
    char cmd;

    printf("Enter command (W/S/A/D/X): ");
    scanf(" %c", &cmd);

    switch (cmd) {
        case CMD_FORWARD:
            vehicle->speed = VEHICLE_MAX_SPEED;
            break;
        case CMD_BACKWARD:
            vehicle->speed = -VEHICLE_MAX_SPEED;
            break;
        case CMD_LEFT:
            vehicle->heading = (vehicle->heading - 1 + 4) % 4;
            break;
        case CMD_RIGHT:
            vehicle->heading = (vehicle->heading + 1) % 4;
            break;
        case CMD_STOP:
            vehicle->speed = 0;
            break;
        default:
            printf("Invalid command\n");
    }
}

// Update vehicle state
void update_vehicle(Vehicle *vehicle) {
    // Update position based on speed and heading
    switch (vehicle->heading) {
        case 0: // North
            vehicle->y -= vehicle->speed;
            break;
        case 1: // East
            vehicle->x += vehicle->speed;
            break;
        case 2: // South
            vehicle->y += vehicle->speed;
            break;
        case 3: // West
            vehicle->x -= vehicle->speed;
            break;
    }

    // Wrap around if vehicle exits environment
    if (vehicle->x < 0) vehicle->x += ENVIRONMENT_WIDTH;
    if (vehicle->x >= ENVIRONMENT_WIDTH) vehicle->x -= ENVIRONMENT_WIDTH;
    if (vehicle->y < 0) vehicle->y += ENVIRONMENT_HEIGHT;
    if (vehicle->y >= ENVIRONMENT_HEIGHT) vehicle->y -= ENVIRONMENT_HEIGHT;
}

// Main simulation loop
int main() {
    Vehicle vehicle;

    // Initialize environment and vehicle
    init_environment();
    init_vehicle(&vehicle);

    // Main simulation loop
    while (1) {
        // Handle remote control commands
        handle_commands(&vehicle);

        // Update vehicle state
        update_vehicle(&vehicle);

        // Draw environment and vehicle
        draw_scene(&vehicle);
    }

    return 0;
}