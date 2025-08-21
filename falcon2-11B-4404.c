//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void print_maze(int maze[][100], int rows, int cols) {
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (maze[i][j] == 1) {
                printf("*");
            } else if (maze[i][j] == 2) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid(int maze[][100], int rows, int cols, int x, int y) {
    if (x >= 0 && x < rows && y >= 0 && y < cols && maze[x][y]!= 2) {
        return 1;
    }
    return 0;
}

int find_maze_route(int maze[][100], int rows, int cols, int start_x, int start_y, int end_x, int end_y) {
    int moves[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    int curr_x = start_x;
    int curr_y = start_y;
    int num_moves = 0;
    int dirs[4] = {0, 1, 2, 3};

    for (int i = 0; i < 4; i++) {
        if (is_valid(maze, rows, cols, curr_x, curr_y) && maze[curr_x][curr_y] == 2) {
            curr_x += moves[i][0];
            curr_y += moves[i][1];
            maze[curr_x][curr_y] = 2;
            num_moves++;
        }
    }

    if (curr_x == end_x && curr_y == end_y) {
        return num_moves;
    }

    return -1;
}

int main() {
    int maze[100][100];
    int rows = 10;
    int cols = 10;
    int start_x = 4;
    int start_y = 4;
    int end_x = 0;
    int end_y = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = 1;
        }
    }

    maze[start_x][start_y] = 2;
    maze[end_x][end_y] = 2;

    int route = find_maze_route(maze, rows, cols, start_x, start_y, end_x, end_y);

    if (route == -1) {
        printf("No valid route found.\n");
    } else {
        printf("Number of moves: %d\n", route);
    }

    return 0;
}