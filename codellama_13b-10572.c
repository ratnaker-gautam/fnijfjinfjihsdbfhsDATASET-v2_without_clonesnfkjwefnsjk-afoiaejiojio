//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: realistic
/*
 * Unique C Maze Route Finder example program in a realistic style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WALL 1
#define PATH 0
#define START 2
#define END 3

#define N 10
#define M 10

// Maze structure
struct maze {
    int maze[N][M];
    int start_x;
    int start_y;
    int end_x;
    int end_y;
};

// Initialize the maze
void init_maze(struct maze *maze) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            maze->maze[i][j] = PATH;
        }
    }
    maze->start_x = 0;
    maze->start_y = 0;
    maze->end_x = N - 1;
    maze->end_y = M - 1;
}

// Print the maze
void print_maze(struct maze *maze) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (maze->maze[i][j] == WALL) {
                printf("##");
            } else if (maze->maze[i][j] == START) {
                printf("@");
            } else if (maze->maze[i][j] == END) {
                printf("$");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Find the shortest path to the end of the maze
void find_shortest_path(struct maze *maze) {
    int visited[N][M] = {0};
    int queue[N * M];
    int front = 0;
    int rear = 0;

    queue[rear++] = maze->start_x * M + maze->start_y;
    visited[maze->start_x][maze->start_y] = 1;

    while (front != rear) {
        int current = queue[front++];
        int x = current / M;
        int y = current % M;

        if (x == maze->end_x && y == maze->end_y) {
            break;
        }

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }

                int new_x = x + i;
                int new_y = y + j;

                if (new_x >= 0 && new_x < N && new_y >= 0 && new_y < M && visited[new_x][new_y] == 0 && maze->maze[new_x][new_y] != WALL) {
                    queue[rear++] = new_x * M + new_y;
                    visited[new_x][new_y] = 1;
                }
            }
        }
    }

    print_maze(maze);
}

int main() {
    struct maze maze;
    init_maze(&maze);

    // Generate the maze
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (rand() % 2 == 0) {
                maze.maze[i][j] = WALL;
            }
        }
    }

    // Find the shortest path
    find_shortest_path(&maze);

    return 0;
}