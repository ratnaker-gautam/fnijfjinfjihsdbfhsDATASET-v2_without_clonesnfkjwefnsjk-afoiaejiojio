//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define TRUE 1
#define FALSE 0
#define MAX_SPEED 100
#define MIN_SPEED 0

// Define the vehicle's speed and direction
int speed = 0;
bool forward = TRUE;

// Define the vehicle's position
int x = 0;
int y = 0;

// Define the map
int map[10][10];

// Function to initialize the map
void init_map() {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            map[i][j] = 0;
        }
    }
}

// Function to move the vehicle
void move_vehicle(int dx, int dy) {
    x += dx;
    y += dy;
}

// Function to draw the map
void draw_map() {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (map[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to handle keyboard input
void handle_input(char input) {
    switch (input) {
        case 'w':
        case 'W':
            move_vehicle(0, -1);
            break;
        case's':
        case 'S':
            move_vehicle(0, 1);
            break;
        case 'a':
        case 'A':
            move_vehicle(-1, 0);
            break;
        case 'd':
        case 'D':
            move_vehicle(1, 0);
            break;
        case 'q':
        case 'Q':
            exit(0);
        default:
            break;
    }
}

// Main function
int main() {
    init_map();
    draw_map();
    while (TRUE) {
        char input = getchar();
        handle_input(input);
        draw_map();
    }
    return 0;
}