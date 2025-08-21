//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Function to create a maze
void create_maze(int maze[100][100], int n, int m) {
    int i, j, k;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if ((i == 0 || i == n - 1) && (j == 0 || j == m - 1)) {
                maze[i][j] = 1;
            }
            else {
                maze[i][j] = 0;
            }
        }
    }
}

// Function to find a route through the maze
int find_route(int maze[100][100], int n, int m, int start_x, int start_y) {
    int x, y, dir;
    int visited[100][100] = {0};
    int start_visited[100][100] = {0};

    start_visited[start_x][start_y] = 1;

    for (x = 0; x < n; x++) {
        for (y = 0; y < m; y++) {
            if (maze[x][y] == 1) {
                dir = 0;
                visited[x][y] = 1;
            }
        }
    }

    while (1) {
        int max_dir = -1;
        int max_count = -1;

        for (dir = 0; dir < 4; dir++) {
            if (!visited[start_x + dir][start_y + dir]) {
                int count = 0;

                for (x = start_x + dir; x < n; x += dir) {
                    for (y = start_y + dir; y < m; y += dir) {
                        if (maze[x][y] == 1) {
                            count++;
                        }
                    }
                }

                if (count > max_count) {
                    max_dir = dir;
                    max_count = count;
                }
            }
        }

        if (max_dir == -1) {
            break;
        }

        start_visited[start_x + max_dir][start_y + max_dir] = 1;
        start_x += max_dir;
        start_y += max_dir;

        for (x = start_x - 1; x < n; x++) {
            for (y = start_y - 1; y < m; y++) {
                if (maze[x][y] == 1 && visited[x][y] == 1) {
                    start_visited[x][y] = 1;
                }
            }
        }
    }

    return 1;
}

// Main function
int main() {
    int maze[100][100] = {0};
    int n = 10;
    int m = 10;
    int start_x = 5;
    int start_y = 5;

    create_maze(maze, n, m);

    int result = find_route(maze, n, m, start_x, start_y);

    if (result == 1) {
        printf("A route exists.\n");
    }
    else {
        printf("No route exists.\n");
    }

    return 0;
}