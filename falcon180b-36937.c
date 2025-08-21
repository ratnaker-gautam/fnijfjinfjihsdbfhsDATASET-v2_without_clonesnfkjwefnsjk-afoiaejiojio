//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3
#define DELAY 10000

// Define the vehicle's position and direction
int x, y;
char direction;

// Define the maze
char maze[HEIGHT][WIDTH];

// Define the function prototypes
void generateMaze();
void drawMaze();
void moveVehicle();

int main() {
    srand(time(NULL));
    generateMaze();
    drawMaze();

    while (1) {
        moveVehicle();
        usleep(DELAY);
    }

    return 0;
}

void generateMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set the vehicle's initial position and direction
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    direction = rand() % 4;
}

void drawMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void moveVehicle() {
    switch (direction) {
        case 0: // Up
            if (y > 0 && maze[y - 1][x] == '.') {
                y--;
            }
            break;
        case 1: // Down
            if (y < HEIGHT - 1 && maze[y + 1][x] == '.') {
                y++;
            }
            break;
        case 2: // Left
            if (x > 0 && maze[y][x - 1] == '.') {
                x--;
            }
            break;
        case 3: // Right
            if (x < WIDTH - 1 && maze[y][x + 1] == '.') {
                x++;
            }
            break;
    }

    // Wrap around the edges of the maze
    if (x < 0) {
        x = WIDTH - 1;
    }
    if (x >= WIDTH) {
        x = 0;
    }
    if (y < 0) {
        y = HEIGHT - 1;
    }
    if (y >= HEIGHT) {
        y = 0;
    }

    // Redraw the maze with the updated vehicle position
    drawMaze();
}