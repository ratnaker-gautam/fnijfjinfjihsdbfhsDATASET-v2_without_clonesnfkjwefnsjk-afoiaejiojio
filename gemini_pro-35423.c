//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10
#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'

// Define the maze structure
typedef struct maze {
    char grid[MAZE_SIZE][MAZE_SIZE];
    int start_x;
    int start_y;
    int end_x;
    int end_y;
} maze;

// Initialize the maze
void init_maze(maze *m) {
    // Set the grid to all walls
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            m->grid[i][j] = WALL;
        }
    }

    // Create a path from the start to the end
    m->start_x = 0;
    m->start_y = 0;
    m->end_x = MAZE_SIZE - 1;
    m->end_y = MAZE_SIZE - 1;
    for (int i = m->start_x; i <= m->end_x; i++) {
        m->grid[i][m->start_y] = PATH;
    }
    for (int i = m->start_y; i <= m->end_y; i++) {
        m->grid[m->end_x][i] = PATH;
    }

    // Add some random walls to the maze
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (m->grid[i][j] == PATH && rand() % 2 == 0) {
                m->grid[i][j] = WALL;
            }
        }
    }
}

// Print the maze
void print_maze(maze *m) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c", m->grid[i][j]);
        }
        printf("\n");
    }
}

// Find the path from the start to the end
int find_path(maze *m) {
    // Create a queue to store the cells to be visited
    int queue[MAZE_SIZE * MAZE_SIZE][2];
    int front = 0;
    int rear = 0;

    // Add the start cell to the queue
    queue[rear][0] = m->start_x;
    queue[rear][1] = m->start_y;
    rear++;

    // While the queue is not empty
    while (front != rear) {
        // Get the next cell from the queue
        int x = queue[front][0];
        int y = queue[front][1];
        front++;

        // If the cell is the end, return true
        if (x == m->end_x && y == m->end_y) {
            return 1;
        }

        // If the cell is not a wall, add its neighbours to the queue
        if (m->grid[x][y] != WALL) {
            // Add the cell to the visited list
            m->grid[x][y] = 'V';

            // Add the north neighbour to the queue
            if (x > 0 && m->grid[x - 1][y] != WALL) {
                queue[rear][0] = x - 1;
                queue[rear][1] = y;
                rear++;
            }

            // Add the east neighbour to the queue
            if (y < MAZE_SIZE - 1 && m->grid[x][y + 1] != WALL) {
                queue[rear][0] = x;
                queue[rear][1] = y + 1;
                rear++;
            }

            // Add the south neighbour to the queue
            if (x < MAZE_SIZE - 1 && m->grid[x + 1][y] != WALL) {
                queue[rear][0] = x + 1;
                queue[rear][1] = y;
                rear++;
            }

            // Add the west neighbour to the queue
            if (y > 0 && m->grid[x][y - 1] != WALL) {
                queue[rear][0] = x;
                queue[rear][1] = y - 1;
                rear++;
            }
        }
    }

    // If the queue is empty, return false
    return 0;
}

// Main function
int main() {
    // Create a maze
    maze m;
    init_maze(&m);

    // Print the maze
    print_maze(&m);

    // Find the path from the start to the end
    int found_path = find_path(&m);

    // Print the result
    if (found_path) {
        printf("Found a path from the start to the end!\n");
    } else {
        printf("Could not find a path from the start to the end.\n");
    }

    return 0;
}