//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

typedef struct {
    int x, y;
} Vehicle;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void display_grid(char grid[GRID_SIZE][GRID_SIZE], Vehicle vehicle) {
    system("clear"); // Clear the console for a fresh display
    grid[vehicle.x][vehicle.y] = 'V'; // Place vehicle in grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    grid[vehicle.x][vehicle.y] = '.'; // Reset position for next display
}

int kbhit(void) {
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

void move_vehicle(Vehicle *vehicle, char direction) {
    switch (direction) {
        case 'w': // up
            if(vehicle->x > 0) vehicle->x--;
            break;
        case 's': // down
            if(vehicle->x < GRID_SIZE - 1) vehicle->x++;
            break;
        case 'a': // left
            if(vehicle->y > 0) vehicle->y--;
            break;
        case 'd': // right
            if(vehicle->y < GRID_SIZE - 1) vehicle->y++;
            break;
        default:
            break;
    }
}

int main() {
    Vehicle vehicle = {GRID_SIZE / 2, GRID_SIZE / 2}; // Start in the center
    char grid[GRID_SIZE][GRID_SIZE];

    printf("Remote Control Vehicle Simulation\n");
    printf("Use 'w' to move up, 's' to move down,\n");
    printf("'a' to move left, 'd' to move right.\n");
    printf("Press 'q' to quit.\n");

    while (1) {
        initialize_grid(grid);
        display_grid(grid, vehicle);
        usleep(200000); // Let the display breathe

        if (kbhit()) {
            char input = getchar();
            if (input == 'q') break; // Exit on 'q'
            move_vehicle(&vehicle, input);
        }
    }

    printf("Simulation ended.\n");
    return 0;
}