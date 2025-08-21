//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Vehicle;

void init_grid(char grid[GRID_SIZE][GRID_SIZE]);
void print_grid(char grid[GRID_SIZE][GRID_SIZE], Vehicle vehicle);
void move_vehicle(Vehicle *vehicle, char direction);
int kbhit();

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Vehicle vehicle = {GRID_SIZE / 2, GRID_SIZE / 2}; // Start in the middle
    char command;

    init_grid(grid);

    while (1) {
        print_grid(grid, vehicle);
        printf("Control the vehicle (w: up, s: down, a: left, d: right, q: quit): \n");
        fflush(stdout);

        // Wait for user input
        while (!kbhit()) {
            usleep(100000); // Sleep for 100 milliseconds
        }

        command = getchar();
        if (command == 'q') {
            printf("Exiting simulation...\n");
            break;
        }
        move_vehicle(&vehicle, command);
        system("clear"); // Clear the terminal for next frame
    }

    return 0;
}

void init_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void print_grid(char grid[GRID_SIZE][GRID_SIZE], Vehicle vehicle) {
    grid[vehicle.y][vehicle.x] = 'V'; // Mark the vehicle's position
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    grid[vehicle.y][vehicle.x] = '.'; // Reset the vehicle's original position
}

void move_vehicle(Vehicle *vehicle, char direction) {
    switch (direction) {
        case 'w':
            if (vehicle->y > 0) vehicle->y--;
            break;
        case 's':
            if (vehicle->y < GRID_SIZE - 1) vehicle->y++;
            break;
        case 'a':
            if (vehicle->x > 0) vehicle->x--;
            break;
        case 'd':
            if (vehicle->x < GRID_SIZE - 1) vehicle->x++;
            break;
        default:
            printf("Invalid command!\n");
            break;
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}