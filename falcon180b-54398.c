//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Vehicle structure
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Vehicle;

// Function to initialize vehicle
void init_vehicle(Vehicle* v) {
    v->x = 0;
    v->y = 0;
    v->speed = 0;
    v->direction = 0;
}

// Function to move vehicle
void move_vehicle(Vehicle* v, int dx, int dy) {
    v->x += dx;
    v->y += dy;
}

// Function to turn vehicle
void turn_vehicle(Vehicle* v, int angle) {
    v->direction += angle;
}

// Function to update vehicle speed
void update_speed(Vehicle* v) {
    if (v->speed < 5) {
        v->speed++;
    } else {
        v->speed = 5;
    }
}

// Function to draw vehicle
void draw_vehicle(Vehicle* v) {
    printf("Vehicle: (%.2d, %.2d) Speed: %d Direction: %d\n", v->x, v->y, v->speed, v->direction);
}

// Function to simulate remote control vehicle
void simulate_vehicle(Vehicle* v) {
    int i;
    int num_commands = rand() % 10 + 1; // Generate random number of commands

    for (i = 0; i < num_commands; i++) {
        int command = rand() % 4; // Generate random command

        switch (command) {
            case 0:
                move_vehicle(v, 0, 1); // Move forward
                break;
            case 1:
                move_vehicle(v, 0, -1); // Move backward
                break;
            case 2:
                turn_vehicle(v, 90); // Turn left
                break;
            case 3:
                turn_vehicle(v, -90); // Turn right
                break;
        }

        printf("Command: %d\n", command);
        draw_vehicle(v);
        sleep(1); // Pause for 1 second
    }
}

int main() {
    srand(time(0)); // Seed random number generator

    Vehicle v;
    init_vehicle(&v);

    simulate_vehicle(&v);

    return 0;
}