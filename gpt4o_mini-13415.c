//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define CAR 'C'

char grid[GRID_SIZE][GRID_SIZE];
int car_x = 5, car_y = 5; // Initial position of the car

void clear_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void place_car() {
    grid[car_y][car_x] = CAR;
}

void display_grid() {
    system("clear"); // Clear terminal for better visibility
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("Use arrow keys to move the car (q to quit).\n");
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    if(ch == 27) { // escape sequence
        getchar(); // skip the '[' character
        ch = getchar(); // get the next character
        return ch;
    }
    return ch;
}

void move_car(int dx, int dy) {
    grid[car_y][car_x] = EMPTY; // Clear current position
    car_x += dx;
    car_y += dy;

    // Keep car within grid bounds
    if (car_x < 0) car_x = 0;
    if (car_x >= GRID_SIZE) car_x = GRID_SIZE - 1;
    if (car_y < 0) car_y = 0;
    if (car_y >= GRID_SIZE) car_y = GRID_SIZE - 1;

    grid[car_y][car_x] = CAR; // Place car in new position
}

int main() {
    // Initialize the grid
    clear_grid();
    place_car();

    // Main loop for user input
    while (1) {
        display_grid();
        int ch = kbhit();

        if (ch == 'q') {
            break; // Quit the program
        } else if (ch == 'A') { // Left
            move_car(-1, 0);
        } else if (ch == 'D') { // Right
            move_car(1, 0);
        } else if (ch == 'B') { // Down
            move_car(0, 1);
        } else if (ch == 'A') { // Up
            move_car(0, -1);
        }
    }

    printf("Thanks for playing with the RC Vehicle Simulation! Goodbye!\n");
    return 0;
}