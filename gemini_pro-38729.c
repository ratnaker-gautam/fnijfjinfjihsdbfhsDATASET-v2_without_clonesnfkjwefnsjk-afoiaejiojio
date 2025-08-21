//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the dimensions of the playing field
#define FIELD_WIDTH 100
#define FIELD_HEIGHT 100

// Define the speed of the vehicle
#define VEHICLE_SPEED 10

// Define the maximum number of obstacles
#define MAX_OBSTACLES 10

// Define the radius of the obstacles
#define OBSTACLE_RADIUS 5

// Define the structure of an obstacle
typedef struct {
    int x;
    int y;
} Obstacle;

// Define the structure of the vehicle
typedef struct {
    int x;
    int y;
    int angle;
} Vehicle;

// Create the playing field
char field[FIELD_WIDTH][FIELD_HEIGHT];

// Create the obstacles
Obstacle obstacles[MAX_OBSTACLES];

// Create the vehicle
Vehicle vehicle;

// Initialize the playing field
void init_field() {
    for (int i = 0; i < FIELD_WIDTH; i++) {
        for (int j = 0; j < FIELD_HEIGHT; j++) {
            field[i][j] = ' ';
        }
    }
}

// Initialize the obstacles
void init_obstacles() {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        obstacles[i].x = rand() % FIELD_WIDTH;
        obstacles[i].y = rand() % FIELD_HEIGHT;
    }
}

// Initialize the vehicle
void init_vehicle() {
    vehicle.x = FIELD_WIDTH / 2;
    vehicle.y = FIELD_HEIGHT / 2;
    vehicle.angle = 0;
}

// Draw the playing field
void draw_field() {
    for (int i = 0; i < FIELD_WIDTH; i++) {
        for (int j = 0; j < FIELD_HEIGHT; j++) {
            printf("%c", field[i][j]);
        }
        printf("\n");
    }
}

// Draw the obstacles
void draw_obstacles() {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        field[obstacles[i].x][obstacles[i].y] = 'O';
    }
}

// Draw the vehicle
void draw_vehicle() {
    field[vehicle.x][vehicle.y] = 'V';
}

// Clear the playing field
void clear_field() {
    for (int i = 0; i < FIELD_WIDTH; i++) {
        for (int j = 0; j < FIELD_HEIGHT; j++) {
            field[i][j] = ' ';
        }
    }
}

// Move the vehicle forward
void move_forward() {
    vehicle.x += VEHICLE_SPEED * cos(vehicle.angle * M_PI / 180);
    vehicle.y += VEHICLE_SPEED * sin(vehicle.angle * M_PI / 180);
}

// Move the vehicle backward
void move_backward() {
    vehicle.x -= VEHICLE_SPEED * cos(vehicle.angle * M_PI / 180);
    vehicle.y -= VEHICLE_SPEED * sin(vehicle.angle * M_PI / 180);
}

// Turn the vehicle left
void turn_left() {
    vehicle.angle -= 10;
}

// Turn the vehicle right
void turn_right() {
    vehicle.angle += 10;
}

// Check if the vehicle has collided with an obstacle
int check_collision() {
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (sqrt((vehicle.x - obstacles[i].x) * (vehicle.x - obstacles[i].x) + (vehicle.y - obstacles[i].y) * (vehicle.y - obstacles[i].y)) < OBSTACLE_RADIUS) {
            return 1;
        }
    }
    return 0;
}

// Main game loop
int main() {
    // Initialize the game
    init_field();
    init_obstacles();
    init_vehicle();

    // Main game loop
    while (1) {
        // Clear the playing field
        clear_field();

        // Draw the obstacles
        draw_obstacles();

        // Draw the vehicle
        draw_vehicle();

        // Check for collisions
        if (check_collision()) {
            printf("Game over!\n");
            break;
        }

        // Draw the playing field
        draw_field();

        // Get the user input
        char input = getchar();

        // Move the vehicle
        switch (input) {
            case 'w':
                move_forward();
                break;
            case 's':
                move_backward();
                break;
            case 'a':
                turn_left();
                break;
            case 'd':
                turn_right();
                break;
            case 'q':
                exit(0);
                break;
        }
    }

    return 0;
}