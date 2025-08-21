//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_maze(int maze[100][100], int rows, int cols) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            if(maze[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int random_walk(int maze[100][100], int rows, int cols, int start_x, int start_y) {
    int i, j;
    int x = start_x;
    int y = start_y;
    int visited[100][100] = {0};
    int num_steps = 0;
    int dirs[8] = {0, 0, 1, -1, 1, -1, -1, 1};
    int dir_index = 0;
    int move_x = 0;
    int move_y = 0;

    while(1) {
        if(visited[x][y] == 1) {
            return -1;
        } else {
            visited[x][y] = 1;
        }

        for(i = 0; i < 8; i++) {
            if(maze[x + dirs[i]][y + dirs[i + 4]] == 1) {
                move_x = dirs[i];
                move_y = dirs[i + 4];
                break;
            }
        }

        num_steps++;
        x += move_x;
        y += move_y;
    }
}

int main() {
    int rows = 20;
    int cols = 20;
    int maze[100][100] = {0};
    int start_x = 10;
    int start_y = 10;
    int num_steps = 0;

    srand(time(NULL));
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            if(rand() % 2 == 0) {
                maze[i][j] = 1;
            } else {
                maze[i][j] = 0;
            }
        }
    }

    printf("Maze:\n");
    print_maze(maze, rows, cols);

    num_steps = random_walk(maze, rows, cols, start_x, start_y);

    printf("Total number of steps: %d\n", num_steps);
    printf("Starting position: (%d, %d)\n", start_x, start_y);

    return 0;
}