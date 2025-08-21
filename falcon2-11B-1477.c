//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to create a maze
void createMaze(int height, int width) {
    int m[height][width];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            m[i][j] = -1;
        }
    }

    // Start from a random point
    int startX = rand() % width;
    int startY = rand() % height;
    m[startY][startX] = 0;

    // Generate maze using a depth-first search algorithm
    int x = startX;
    int y = startY;
    int directions[] = {-1, 0, 1, 0};
    int d = rand() % 4;
    int steps = 0;
    while (m[y][x]!= -1) {
        steps++;
        for (int i = 0; i < 4; i++) {
            int newX = x + directions[i];
            int newY = y + directions[i + 1];
            if (newX >= 0 && newX < width && newY >= 0 && newY < height && m[newY][newX] == -1) {
                m[newY][newX] = steps + 1;
                x = newX;
                y = newY;
                d = i;
                break;
            }
        }
    }

    // Print the maze
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int height = 20;
    int width = 30;
    createMaze(height, width);
    return 0;
}