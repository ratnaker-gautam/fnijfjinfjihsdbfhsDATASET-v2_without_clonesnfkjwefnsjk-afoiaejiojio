//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 10

// Define the remote control vehicle
typedef struct {
    char symbol;
    int x, y;
    int dx, dy;
} Vehicle;

// Initialize the remote control vehicle
void init_vehicle(Vehicle *vehicle) {
    vehicle->symbol = '@';
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->dx = 0;
    vehicle->dy = 0;
}

// Move the remote control vehicle
void move_vehicle(Vehicle *vehicle) {
    if (vehicle->dx == 0 && vehicle->dy == 0) {
        if (rand() % 2 == 0) {
            vehicle->dx = SPEED;
        } else {
            vehicle->dy = SPEED;
        }
    }
    vehicle->x += vehicle->dx;
    vehicle->y += vehicle->dy;
}

// Draw the remote control vehicle
void draw_vehicle(Vehicle *vehicle, char grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == vehicle->y && j == vehicle->x) {
                grid[i][j] = vehicle->symbol;
            }
        }
    }
}

// Simulate the remote control vehicle
void simulate_vehicle(Vehicle *vehicle, char grid[WIDTH][HEIGHT]) {
    init_vehicle(vehicle);
    srand(time(NULL));
    int game_over = 0;
    while (!game_over) {
        system("clear");
        draw_vehicle(vehicle, grid);
        printf("\n");
        move_vehicle(vehicle);
        if (vehicle->x < 0 || vehicle->x >= WIDTH || vehicle->y < 0 || vehicle->y >= HEIGHT) {
            game_over = 1;
        }
    }
}

int main() {
    char grid[WIDTH][HEIGHT];
    memset(grid, '#', sizeof(grid));
    Vehicle vehicle;
    simulate_vehicle(&vehicle, grid);
    return 0;
}