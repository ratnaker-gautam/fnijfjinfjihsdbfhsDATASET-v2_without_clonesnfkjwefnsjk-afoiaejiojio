//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void initializeMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = '#'; // Wall
            } else {
                maze[i][j] = ' '; // Path
            }
            visited[i][j] = 0; // Not visited
        }
    }
}

void displayMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void createMaze(int x, int y) {
    visited[y][x] = 1;
    
    // Random directions (N, S, E, W)
    int directions[4][2] = { {0, -2}, {0, 2}, {2, 0}, {-2, 0} };
    for (int i = 0; i < 4; i++) {
        int randomIndex = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[randomIndex][0];
        directions[i][1] = directions[randomIndex][1];
        directions[randomIndex][0] = tempX;
        directions[randomIndex][1] = tempY;
    }

    for(int i = 0; i < 4; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];

        int newX = x + dx;
        int newY = y + dy;

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && !visited[newY][newX]) {
            maze[y + dy / 2][x + dx / 2] = ' '; // Remove wall
            createMaze(newX, newY);
        }
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed
    initializeMaze();  // Create initial maze structure
    createMaze(1, 1);  // Start maze generation from (1,1)

    printf("Generated Maze:\n");
    displayMaze();     // Display the generated maze

    return 0;
}