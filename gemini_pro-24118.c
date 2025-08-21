//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21
#define PIXELS_PER_CELL 10

typedef struct {
    int x;
    int y;
} point_t;

typedef struct {
    point_t position;
    bool visited;
} cell_t;

cell_t maze[MAZE_WIDTH][MAZE_HEIGHT];

void initialize_maze() {
    for (int x = 0; x < MAZE_WIDTH; x++) {
        for (int y = 0; y < MAZE_HEIGHT; y++) {
            maze[x][y].position.x = x;
            maze[x][y].position.y = y;
            maze[x][y].visited = false;
        }
    }
}

void generate_maze(point_t start_position) {
    srand(time(NULL));

    cell_t stack[MAZE_WIDTH * MAZE_HEIGHT];
    int stack_size = 0;

    cell_t current_cell = maze[start_position.x][start_position.y];
    current_cell.visited = true;

    while (true) {
        // Check if the current cell has any unvisited neighbors
        int num_unvisited_neighbors = 0;
        point_t neighbors[4] = {
            {current_cell.position.x - 1, current_cell.position.y},
            {current_cell.position.x + 1, current_cell.position.y},
            {current_cell.position.x, current_cell.position.y - 1},
            {current_cell.position.x, current_cell.position.y + 1}
        };

        for (int i = 0; i < 4; i++) {
            point_t neighbor = neighbors[i];
            if (neighbor.x >= 0 && neighbor.x < MAZE_WIDTH && neighbor.y >= 0 && neighbor.y < MAZE_HEIGHT && !maze[neighbor.x][neighbor.y].visited) {
                num_unvisited_neighbors++;
            }
        }

        // If there are no unvisited neighbors, backtrack
        if (num_unvisited_neighbors == 0) {
            if (stack_size == 0) {
                break;
            }

            stack_size--;
            current_cell = stack[stack_size];
        }
        // Otherwise, choose a random unvisited neighbor and move to it
        else {
            int random_neighbor_index = rand() % num_unvisited_neighbors;
            int unvisited_neighbor_count = 0;

            for (int i = 0; i < 4; i++) {
                point_t neighbor = neighbors[i];
                if (neighbor.x >= 0 && neighbor.x < MAZE_WIDTH && neighbor.y >= 0 && neighbor.y < MAZE_HEIGHT && !maze[neighbor.x][neighbor.y].visited) {
                    if (unvisited_neighbor_count == random_neighbor_index) {
                        current_cell = maze[neighbor.x][neighbor.y];
                        current_cell.visited = true;

                        stack[stack_size] = current_cell;
                        stack_size++;

                        break;
                    }

                    unvisited_neighbor_count++;
                }
            }
        }
    }
}

void print_maze() {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (maze[x][y].visited) {
                printf(" ");
            } else {
                printf("#");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize_maze();
    generate_maze((point_t) {0, 0});
    print_maze();

    return 0;
}