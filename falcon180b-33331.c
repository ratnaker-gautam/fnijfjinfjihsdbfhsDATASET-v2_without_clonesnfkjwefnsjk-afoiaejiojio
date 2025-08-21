//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50

// Define the directions
#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

// Define the initial position of the vehicle
int row = 0;
int col = 0;

// Define the speed of the vehicle
int speed = 5;

// Define the direction of the vehicle
int dir = UP;

// Define the function prototypes
void draw_vehicle(int row, int col);
void move_vehicle(int dir);
void change_direction(int dir);
void drive_vehicle();

int main() {
    srand(time(NULL));

    // Initialize the screen
    system("clear");

    // Draw the initial position of the vehicle
    draw_vehicle(row, col);

    // Start the simulation
    drive_vehicle();

    return 0;
}

// Draw the vehicle at the given position
void draw_vehicle(int row, int col) {
    printf("\033[H"); // Move the cursor to the home position
    printf("\033[2J"); // Clear the screen
    for (int i = 0; i < row; i++) {
        printf("\n");
    }
    for (int i = 0; i < col; i++) {
        printf(" ");
    }
    printf("\033[H"); // Move the cursor back to the home position
}

// Move the vehicle in the given direction
void move_vehicle(int dir) {
    switch (dir) {
        case UP:
            row--;
            break;
        case DOWN:
            row++;
            break;
        case LEFT:
            col--;
            break;
        case RIGHT:
            col++;
            break;
    }
}

// Change the direction of the vehicle
void change_direction(int dir) {
    if (dir == UP) {
        dir = RIGHT;
    } else if (dir == DOWN) {
        dir = LEFT;
    } else if (dir == LEFT) {
        dir = DOWN;
    } else {
        dir = UP;
    }
}

// Drive the vehicle
void drive_vehicle() {
    int count = 0;
    while (count < 100) {
        move_vehicle(dir);
        draw_vehicle(row, col);
        usleep(speed * 1000000);
        count++;
    }
    change_direction(dir);
}