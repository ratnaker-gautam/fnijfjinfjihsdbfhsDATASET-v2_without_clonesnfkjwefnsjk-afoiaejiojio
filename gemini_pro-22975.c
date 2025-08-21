//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 10

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point position;
    int visited;
} cell;

cell maze[MAZE_WIDTH][MAZE_HEIGHT];

void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[j][i].visited == 0) {
                printf("[]");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void generate_maze() {
    // Initialize the maze
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j].visited = 0;
        }
    }

    srand(time(NULL));

    // Start at the top-left corner
    point current_position = {0, 0};
    maze[current_position.x][current_position.y].visited = 1;

    // While there are still unvisited cells
    while (1) {
        // Find all the unvisited neighbors of the current cell
        point neighbors[4];
        int num_neighbors = 0;
        if (current_position.x > 0 && maze[current_position.x - 1][current_position.y].visited == 0) {
            neighbors[num_neighbors++] = (point){current_position.x - 1, current_position.y};
        }
        if (current_position.y > 0 && maze[current_position.x][current_position.y - 1].visited == 0) {
            neighbors[num_neighbors++] = (point){current_position.x, current_position.y - 1};
        }
        if (current_position.x < MAZE_WIDTH - 1 && maze[current_position.x + 1][current_position.y].visited == 0) {
            neighbors[num_neighbors++] = (point){current_position.x + 1, current_position.y};
        }
        if (current_position.y < MAZE_HEIGHT - 1 && maze[current_position.x][current_position.y + 1].visited == 0) {
            neighbors[num_neighbors++] = (point){current_position.x, current_position.y + 1};
        }

        // If there are no unvisited neighbors, then we're done
        if (num_neighbors == 0) {
            break;
        }

        // Choose a random unvisited neighbor
        int random_neighbor = rand() % num_neighbors;
        point next_position = neighbors[random_neighbor];

        // Carve a path between the current cell and the next cell
        if (next_position.x == current_position.x) {
            maze[current_position.x][(current_position.y + next_position.y) / 2].visited = 1;
        } else {
            maze[(current_position.x + next_position.x) / 2][current_position.y].visited = 1;
        }

        // Update the current position
        current_position = next_position;
        maze[current_position.x][current_position.y].visited = 1;
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}