//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 100
#define DELAY 10

// Draw the remote control vehicle
void draw_vehicle(int x, int y) {
    printf("\033[H"); // Move cursor to home position
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("\033[31mX\033[0m"); // Red X for vehicle
            } else if (i == y) {
                printf("\033[32m-\033[0m"); // Green dash for road
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Move the remote control vehicle
void move_vehicle(int *x, int *y, int direction) {
    switch (direction) {
        case 0: // Up
            (*y)--;
            break;
        case 1: // Down
            (*y)++;
            break;
        case 2: // Left
            (*x)--;
            break;
        case 3: // Right
            (*x)++;
            break;
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator

    int x = 0; // Initial position of remote control vehicle
    int y = 0;

    while (1) {
        // Clear screen
        system("clear");

        // Draw remote control vehicle
        draw_vehicle(x, y);

        // Get user input for direction
        int direction;
        printf("Enter direction (0-Up, 1-Down, 2-Left, 3-Right): ");
        scanf("%d", &direction);

        // Move remote control vehicle
        move_vehicle(&x, &y, direction);

        // Delay
        usleep(DELAY * SPEED);
    }

    return 0;
}