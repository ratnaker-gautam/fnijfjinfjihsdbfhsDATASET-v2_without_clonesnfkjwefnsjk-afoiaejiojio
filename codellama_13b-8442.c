//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 10 // maze size
#define N 10 // maze size

void generateMaze(int maze[M][N]) {
    int i, j, k, visited[M][N];

    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            maze[i][j] = 0;
            visited[i][j] = 0;
        }
    }

    // start from the center
    int x = M / 2, y = N / 2;
    maze[x][y] = 1;
    visited[x][y] = 1;

    // generate the maze
    while (1) {
        // random direction
        int dir = rand() % 4;

        // check if the direction is valid
        if (dir == 0 && x > 0 && maze[x - 1][y] == 0 && visited[x - 1][y] == 0) {
            maze[x - 1][y] = 1;
            visited[x - 1][y] = 1;
            x--;
        } else if (dir == 1 && y < N - 1 && maze[x][y + 1] == 0 && visited[x][y + 1] == 0) {
            maze[x][y + 1] = 1;
            visited[x][y + 1] = 1;
            y++;
        } else if (dir == 2 && x < M - 1 && maze[x + 1][y] == 0 && visited[x + 1][y] == 0) {
            maze[x + 1][y] = 1;
            visited[x + 1][y] = 1;
            x++;
        } else if (dir == 3 && y > 0 && maze[x][y - 1] == 0 && visited[x][y - 1] == 0) {
            maze[x][y - 1] = 1;
            visited[x][y - 1] = 1;
            y--;
        } else {
            break;
        }
    }
}

int main() {
    int maze[M][N];
    generateMaze(maze);

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }

    return 0;
}