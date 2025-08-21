//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct maze {
    int size;
    int **maze;
} Maze;

Maze* create_maze(int size) {
    Maze* maze = (Maze*) malloc(sizeof(Maze));
    maze->size = size;
    maze->maze = (int**) malloc(size * sizeof(int*));

    for (int i = 0; i < size; i++) {
        maze->maze[i] = (int*) malloc(size * sizeof(int));
    }

    return maze;
}

void destroy_maze(Maze* maze) {
    for (int i = 0; i < maze->size; i++) {
        free(maze->maze[i]);
    }

    free(maze->maze);
    free(maze);
}

void print_maze(Maze* maze) {
    for (int i = 0; i < maze->size; i++) {
        for (int j = 0; j < maze->size; j++) {
            printf("%d ", maze->maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int size = 10;
    Maze* maze = create_maze(size);

    // Fill the maze with 0s and 1s
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i == 0 || j == 0 || i == size - 1 || j == size - 1) {
                maze->maze[i][j] = 0;
            } else {
                maze->maze[i][j] = 1;
            }
        }
    }

    print_maze(maze);

    // Find the route from (0, 0) to (size - 1, size - 1)
    int route[size][size];
    int current_position[2];
    current_position[0] = 0;
    current_position[1] = 0;

    route[0][0] = 1;

    int visited[size][size];
    memset(visited, 0, sizeof(visited));

    while (current_position[0]!= size - 1 || current_position[1]!= size - 1) {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (maze->maze[i][j] == 0 && visited[i][j] == 0) {
                    visited[i][j] = 1;
                    current_position[0] = i;
                    current_position[1] = j;

                    int row = i;
                    int col = j;

                    while (row!= current_position[0] || col!= current_position[1]) {
                        route[row][col] = 1;
                        row--;
                        col--;
                    }
                }
            }
        }
    }

    printf("The route from (0, 0) to (size - 1, size - 1) is:\n");
    print_maze(route);

    destroy_maze(maze);

    return 0;
}