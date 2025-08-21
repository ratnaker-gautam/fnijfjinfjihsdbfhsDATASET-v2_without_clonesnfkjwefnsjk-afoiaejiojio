//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generateMaze(int maze[100][100], int startX, int startY) {
    // Start from the top-left corner of the maze
    maze[startX][startY] = 1;

    // Recursively generate the maze by adding walls and paths
    if (startX > 0)
        generateMaze(maze, startX - 1, startY);
    if (startY > 0)
        generateMaze(maze, startX, startY - 1);

    // Move one step in a random direction (up, down, left, or right)
    int dx = rand() % 4;
    int dy = rand() % 4;
    if (dx == 0)
        dy = (dy + 1) % 4;
    else if (dx == 1)
        dy = (dy - 1) % 4;
    else if (dx == 2)
        dx = (dx + 1) % 4;
    else if (dx == 3)
        dx = (dx - 1) % 4;

    // Add a wall in the current direction
    maze[startX + dx][startY + dy] = 1;

    // Recursively generate the maze in the current direction
    if (dx > 0)
        generateMaze(maze, startX + dx - 1, startY + dy);
    if (dy > 0)
        generateMaze(maze, startX + dx, startY + dy - 1);
}

int main() {
    int maze[100][100];
    int startX, startY;

    // Create the maze
    srand(time(NULL));
    for (startX = 0; startX < 100; startX++) {
        for (startY = 0; startY < 100; startY++) {
            maze[startX][startY] = 0;
        }
    }
    startX = (rand() % 100) + 1;
    startY = (rand() % 100) + 1;
    generateMaze(maze, startX, startY);

    // Print the maze
    for (startX = 0; startX < 100; startX++) {
        for (startY = 0; startY < 100; startY++) {
            if (maze[startX][startY] == 1)
                printf("X");
            else if (maze[startX][startY] == 2)
                printf(" ");
            else
                printf("#");
        }
        printf("\n");
    }

    return 0;
}