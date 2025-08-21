//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random maze
void generateMaze(int width, int height) {
    // Create a 2D array to store the maze
    int maze[width][height];

    // Initialize the maze with walls (1)
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            maze[i][j] = 1;
        }
    }

    // Start from a random position
    int startX = rand() % width;
    int startY = rand() % height;

    // Create a path from the start position to the end position
    int endX = rand() % width;
    int endY = rand() % height;

    // Use DFS to find the shortest path
    int path[width * height];
    int currentX = startX;
    int currentY = startY;
    int pathLength = 0;
    int visited[width * height];
    memset(visited, 0, sizeof(visited));

    do {
        path[pathLength] = currentX * width + currentY;
        visited[path[pathLength]] = 1;
        currentX = currentX - 1;
        currentY = currentY - 1;
        pathLength++;
    } while (currentX >= 0 && currentY >= 0);

    currentX = startX;
    currentY = startY;
    pathLength = 0;

    do {
        path[pathLength] = currentX * width + currentY;
        visited[path[pathLength]] = 1;
        currentX = currentX + 1;
        currentY = currentY + 1;
        pathLength++;
    } while (currentX < width && currentY < height);

    currentX = endX;
    currentY = endY;
    pathLength = 0;

    do {
        path[pathLength] = currentX * width + currentY;
        visited[path[pathLength]] = 1;
        currentX = currentX - 1;
        currentY = currentY - 1;
        pathLength++;
    } while (currentX >= 0 && currentY >= 0);

    currentX = endX;
    currentY = endY;
    pathLength = 0;

    do {
        path[pathLength] = currentX * width + currentY;
        visited[path[pathLength]] = 1;
        currentX = currentX + 1;
        currentY = currentY + 1;
        pathLength++;
    } while (currentX < width && currentY < height);

    // Draw the maze
    printf("Maze: \n");
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else if (visited[i * width + j]) {
                printf("*");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }

    // Print the path
    printf("Path: \n");
    for (int i = 0; i < pathLength; i++) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

int main() {
    int width = 10;
    int height = 10;
    generateMaze(width, height);
    return 0;
}