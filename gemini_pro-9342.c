//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

int maze[MAZE_WIDTH][MAZE_HEIGHT];

void generate_maze() {
    int i, j;

    // Initialize the maze to all walls
    for (i = 0; i < MAZE_WIDTH; i++) {
        for (j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j] = 1;
        }
    }

    // Create the starting point
    maze[0][0] = 0;

    // Create the ending point
    maze[MAZE_WIDTH - 1][MAZE_HEIGHT - 1] = 0;

    // Generate the maze using a depth-first search algorithm
    int stack[MAZE_WIDTH * MAZE_HEIGHT];
    int stack_top = 0;
    int current_x = 0;
    int current_y = 0;
    int directions[4] = {0, 1, 2, 3};
    while (stack_top > 0 || current_x != MAZE_WIDTH - 1 || current_y != MAZE_HEIGHT - 1) {
        // Check if there are any unvisited neighbors
        int unvisited_neighbors = 0;
        if (current_x > 0 && maze[current_x - 1][current_y] == 1) {
            unvisited_neighbors++;
        }
        if (current_y > 0 && maze[current_x][current_y - 1] == 1) {
            unvisited_neighbors++;
        }
        if (current_x < MAZE_WIDTH - 1 && maze[current_x + 1][current_y] == 1) {
            unvisited_neighbors++;
        }
        if (current_y < MAZE_HEIGHT - 1 && maze[current_x][current_y + 1] == 1) {
            unvisited_neighbors++;
        }

        // If there are unvisited neighbors, choose one randomly and add it to the stack
        if (unvisited_neighbors > 0) {
            int random_direction = rand() % unvisited_neighbors;
            int direction = -1;
            for (i = 0; i < 4; i++) {
                if (directions[i] != -1) {
                    if (random_direction == 0) {
                        direction = directions[i];
                        break;
                    }
                    random_direction--;
                }
            }

            switch (direction) {
                case 0:
                    if (current_x > 0 && maze[current_x - 1][current_y] == 1) {
                        stack[stack_top++] = current_x;
                        stack[stack_top++] = current_y;
                        maze[current_x - 1][current_y] = 0;
                        current_x--;
                    }
                    break;
                case 1:
                    if (current_y > 0 && maze[current_x][current_y - 1] == 1) {
                        stack[stack_top++] = current_x;
                        stack[stack_top++] = current_y;
                        maze[current_x][current_y - 1] = 0;
                        current_y--;
                    }
                    break;
                case 2:
                    if (current_x < MAZE_WIDTH - 1 && maze[current_x + 1][current_y] == 1) {
                        stack[stack_top++] = current_x;
                        stack[stack_top++] = current_y;
                        maze[current_x + 1][current_y] = 0;
                        current_x++;
                    }
                    break;
                case 3:
                    if (current_y < MAZE_HEIGHT - 1 && maze[current_x][current_y + 1] == 1) {
                        stack[stack_top++] = current_x;
                        stack[stack_top++] = current_y;
                        maze[current_x][current_y + 1] = 0;
                        current_y++;
                    }
                    break;
            }
        } else {
            // If there are no unvisited neighbors, pop the last position from the stack
            current_x = stack[--stack_top];
            current_y = stack[--stack_top];
        }
    }
}

void print_maze() {
    int i, j;

    for (i = 0; i < MAZE_WIDTH; i++) {
        for (j = 0; j < MAZE_HEIGHT; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_maze();
    print_maze();

    return 0;
}