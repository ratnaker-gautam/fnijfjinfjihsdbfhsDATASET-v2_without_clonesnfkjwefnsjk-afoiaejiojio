//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: surrealist
#include <stdio.h>
#include <time.h>

const int WIDTH = 800;
const int HEIGHT = 600;

int main() {
    int i, j, k;
    char grid[WIDTH][HEIGHT];

    // Initialize the grid with random characters
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 256;
        }
    }

    // Create a "car" at the center of the grid
    int carX = WIDTH / 2;
    int carY = HEIGHT / 2;
    grid[carX][carY] = '*';

    // Create a "destination" at the edge of the grid
    int destX = rand() % WIDTH;
    int destY = rand() % HEIGHT;
    grid[destX][destY] = 'D';

    // Simulate the traffic flow
    while (carX != destX || carY != destY) {
        // Clear the previous position of the car
        grid[carX][carY] = ' ';

        // Calculate the direction of the car
        int dx = destX - carX;
        int dy = destY - carY;
        if (abs(dx) > abs(dy)) {
            if (dx > 0) {
                carX++;
            } else {
                carX--;
            }
        } else {
            if (dy > 0) {
                carY++;
            } else {
                carY--;
            }
        }

        // Check for collisions
        if (grid[carX][carY] == 'X') {
            // Crash!
            grid[carX][carY] = '!';
            break;
        } else if (grid[carX][carY] != 'D') {
            // Just move over
            grid[carX][carY] = '*';
        } else {
            // Destination reached!
            grid[carX][carY] = 'O';
            break;
        }

        // Generate new obstacles
        for (i = 0; i < WIDTH * HEIGHT / 100; i++) {
            int x = rand() % WIDTH;
            int y = rand() % HEIGHT;
            if (grid[x][y] == ' ') {
                grid[x][y] = 'X';
            }
        }

        // Update the display
        printf("\n");
        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (grid[i][j] == '\0') {
                    grid[i][j] = ' ';
                }
                printf("%c", grid[i][j]);
            }
            printf("|\n");
        }
    }

    return 0;
}