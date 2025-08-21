//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdlib.h>
#include <stdio.h>

#define WIDTH 80
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generate_maze() {
    // Initialize maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    // Create a stack of cells to visit
    int stack[HEIGHT * WIDTH];
    int stack_top = 0;

    // Start at the top-left corner
    int current_x = 0;
    int current_y = 0;

    // While there are still cells to visit
    while (stack_top > 0) {
        // If the current cell has any unvisited neighbors
        if (has_unvisited_neighbors(current_x, current_y)) {
            // Push the current cell onto the stack
            stack[stack_top++] = current_x;
            stack[stack_top++] = current_y;

            // Choose a random unvisited neighbor
            int neighbor_x = choose_random_unvisited_neighbor(current_x, current_y);
            int neighbor_y = choose_random_unvisited_neighbor(current_x, current_y);

            // Remove the wall between the current cell and the neighbor
            maze[current_x][current_y] &= ~(1 << (get_direction(current_x, current_y, neighbor_x, neighbor_y)));
            maze[neighbor_x][neighbor_y] &= ~(1 << (get_direction(neighbor_x, neighbor_y, current_x, current_y)));

            // Set the neighbor as the current cell
            current_x = neighbor_x;
            current_y = neighbor_y;
        } else {
            // Pop the current cell from the stack
            current_x = stack[--stack_top];
            current_y = stack[--stack_top];
        }
    }
}

int has_unvisited_neighbors(int x, int y) {
    // Check if the cell to the right is unvisited
    if (x + 1 < WIDTH && maze[y][x + 1] == 1) {
        return 1;
    }

    // Check if the cell to the bottom is unvisited
    if (y + 1 < HEIGHT && maze[y + 1][x] == 1) {
        return 1;
    }

    // Check if the cell to the left is unvisited
    if (x - 1 >= 0 && maze[y][x - 1] == 1) {
        return 1;
    }

    // Check if the cell to the top is unvisited
    if (y - 1 >= 0 && maze[y - 1][x] == 1) {
        return 1;
    }

    // No unvisited neighbors
    return 0;
}

int choose_random_unvisited_neighbor(int x, int y) {
    // Get a list of unvisited neighbors
    int unvisited_neighbors[4];
    int num_unvisited_neighbors = 0;
    if (x + 1 < WIDTH && maze[y][x + 1] == 1) {
        unvisited_neighbors[num_unvisited_neighbors++] = x + 1;
    }
    if (y + 1 < HEIGHT && maze[y + 1][x] == 1) {
        unvisited_neighbors[num_unvisited_neighbors++] = y + 1;
    }
    if (x - 1 >= 0 && maze[y][x - 1] == 1) {
        unvisited_neighbors[num_unvisited_neighbors++] = x - 1;
    }
    if (y - 1 >= 0 && maze[y - 1][x] == 1) {
        unvisited_neighbors[num_unvisited_neighbors++] = y - 1;
    }

    // Choose a random unvisited neighbor
    return unvisited_neighbors[rand() % num_unvisited_neighbors];
}

int get_direction(int x1, int y1, int x2, int y2) {
    if (x1 + 1 == x2) {
        return 1;
    } else if (y1 + 1 == y2) {
        return 2;
    } else if (x1 - 1 == x2) {
        return 3;
    } else {
        return 4;
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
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
    generate_maze();
    print_maze();
    return 0;
}