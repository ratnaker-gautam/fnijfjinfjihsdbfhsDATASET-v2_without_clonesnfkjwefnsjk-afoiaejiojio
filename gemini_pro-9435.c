//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 10
#define M 10

int maze[N][M];

void shuffle(int *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    // Initialize the maze with walls
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            maze[i][j] = 1;
        }
    }

    // Create a list of all the cells in the maze
    int cells[N * M];
    for (int i = 0; i < N * M; i++) {
        cells[i] = i;
    }
    
    //shuffle the cells


    //Shuffle the list of cells
    shuffle(cells, N * M);

    // Create the maze by carving out paths between cells
    for (int i = 0; i < N * M; i++) {
        int cell = cells[i];
        int x = cell / M;
        int y = cell % M;

        // Check if the cell is already part of a path
        if (maze[x][y] == 0) {
            continue;
        }

        // Choose a random direction to carve out a path
        int directions[4] = {0, 1, 2, 3};
        shuffle(directions, 4);

        for (int j = 0; j < 4; j++) {
            int direction = directions[j];
            int nx = x;
            int ny = y;

            switch (direction) {
                case 0:
                    nx--;
                    break;
                case 1:
                    ny++;
                    break;
                case 2:
                    nx++;
                    break;
                case 3:
                    ny--;
                    break;
            }

            // Check if the new cell is within the bounds of the maze
            if (nx < 0 || nx >= N || ny < 0 || ny >= M) {
                continue;
            }

            // Check if the new cell is already part of a path
            if (maze[nx][ny] == 0) {
                continue;
            }

            // Carve out a path between the two cells
            maze[x][y] = 0;
            maze[nx][ny] = 0;
            break;
        }
    }

    // Print the maze
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}