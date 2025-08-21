//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#'; // Fill maze with walls
            visited[y][x] = 0; // Initialize visited array
        }
    }
}

void printMaze() {
    printf("\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == '#') {
                printf("\033[0;31m%c\033[0m", maze[y][x]); // Red color for walls
            } else if (maze[y][x] == ' ') {
                printf("\033[0;32m%c\033[0m", maze[y][x]); // Green color for paths
            } else {
                printf("%c", maze[y][x]); // Default color for other characters
            }
        }
        printf("\n");
    }
}

void generatePath(int x, int y) {
    int dx[4] = { 1, -1, 0, 0 };
    int dy[4] = { 0, 0, 1, -1 };
    
    // Randomize directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = dx[i], tempY = dy[i];
        dx[i] = dx[j];
        dy[i] = dy[j];
        dx[j] = tempX;
        dy[j] = tempY;
    }
    
    for (int i = 0; i < 4; i++) {
        int newX = x + dx[i] * 2;
        int newY = y + dy[i] * 2;

        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1) {
            if (maze[newY][newX] == '#') {
                maze[newY][newX] = ' '; // Create a path
                maze[y + dy[i]][x + dx[i]] = ' '; // Connect to the new path
                generatePath(newX, newY);
            }
        }
    }
}

void addSurrealElements() {
    // Place surreal elements intermittently in the maze
    for (int count = 0; count < 5; count++) {
        int posX = rand() % (WIDTH - 2) + 1;
        int posY = rand() % (HEIGHT - 2) + 1;

        if (maze[posY][posX] == ' ') {
            maze[posY][posX] = '@'; // Adding surreal element
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeMaze();
    
    // Begin maze generation from a random starting point
    int startX = rand() % (WIDTH / 2) * 2 + 1;
    int startY = rand() % (HEIGHT / 2) * 2 + 1;
    maze[startY][startX] = ' '; // Starting point

    generatePath(startX, startY);
    addSurrealElements(); // Add surreal elements after generating paths
   
    printMaze(); // Print the generated maze

    return 0;
}