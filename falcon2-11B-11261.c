//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generate_maze(int rows, int cols, int start_x, int start_y, int **maze, int **visited) {
    int x, y;
    int width = rows - 1;
    int height = cols - 1;
    int current_x, current_y;
    int adjacent_cells = 0;
    int *adj_cells;

    srand(time(NULL));

    // Set up maze and visited arrays
    for (x = 0; x < rows; x++) {
        for (y = 0; y < cols; y++) {
            maze[x][y] = -1;
            visited[x][y] = -1;
        }
    }

    maze[start_x][start_y] = 0;
    visited[start_x][start_y] = 0;

    // Recursive function to generate maze
    void generate_adjacent_cells(int x, int y, int *adj_cells) {
        adj_cells[adjacent_cells++] = (x - 1 < 0 || visited[x - 1][y] == -1? (x - 1) : -1);
        adj_cells[adjacent_cells++] = (y - 1 < 0 || visited[x][y - 1] == -1? (y - 1) : -1);
        adj_cells[adjacent_cells++] = (x + 1 > width || visited[x + 1][y] == -1? (x + 1) : -1);
        adj_cells[adjacent_cells++] = (y + 1 > height || visited[x][y + 1] == -1? (y + 1) : -1);
    }

    while (adjacent_cells > 0) {
        adjacent_cells = 0;
        current_x = 0;
        current_y = 0;
        adj_cells = malloc(sizeof(int) * adjacent_cells);
        generate_adjacent_cells(start_x, start_y, adj_cells);
        for (x = 0; x < adjacent_cells; x++) {
            if (adj_cells[x] >= 0) {
                visited[adj_cells[x]][adj_cells[x] / width] = 0;
                generate_maze(rows, cols, adj_cells[x], adj_cells[x] / width, maze, visited);
            }
        }
        free(adj_cells);
    }

    return 0;
}

int main() {
    int rows = 10, cols = 10;
    int start_x = rand() % rows + 1, start_y = rand() % cols + 1;
    int **maze = malloc(rows * sizeof(int *));
    int **visited = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        maze[i] = malloc(cols * sizeof(int));
        visited[i] = malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) {
            maze[i][j] = -1;
            visited[i][j] = -1;
        }
    }
    generate_maze(rows, cols, start_x, start_y, maze, visited);
    printf("Maze: \n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    return 0;
}