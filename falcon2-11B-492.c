//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int rows;
    int cols;
    int **maze;
} Maze;

void generate_maze(Maze *maze, int width, int height) {
    maze->rows = height;
    maze->cols = width;
    maze->maze = (int **)malloc(maze->rows * sizeof(int *));
    for (int i = 0; i < maze->rows; i++) {
        maze->maze[i] = (int *)malloc(maze->cols * sizeof(int));
        for (int j = 0; j < maze->cols; j++) {
            maze->maze[i][j] = 0;
        }
    }
    
    // generate maze using recursive backtracker algorithm
    generate_maze_recursive(maze, 0, 0, width, height);
}

void generate_maze_recursive(Maze *maze, int x, int y, int width, int height) {
    if (x >= width || y >= height) {
        return;
    }
    maze->maze[x][y] = 1;
    generate_maze_recursive(maze, x + 1, y, width, height);
    generate_maze_recursive(maze, x, y + 1, width, height);
}

int main() {
    srand(time(NULL));
    int width = 10;
    int height = 10;
    Maze maze = {width, height, NULL};
    generate_maze(&maze, width, height);
    
    // print maze
    printf("Maze\n");
    for (int i = 0; i < maze.rows; i++) {
        for (int j = 0; j < maze.cols; j++) {
            if (maze.maze[i][j] == 1) {
                printf("X ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    
    return 0;
}