//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// The maze is represented as a 2D array of characters.
// Each character represents a different type of tile in the maze.
// The possible tile types are:
//   '#' - Wall
//   '.' - Open space
//   'S' - Start
//   'E' - End
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// The coordinates of the start and end points of the maze.
int start_x, start_y, end_x, end_y;

// A queue of cells to be visited.
struct queue {
    int x, y;
    struct queue *next;
};

// A function to add a cell to the queue.
void enqueue(struct queue **head, int x, int y) {
    struct queue *new_cell = malloc(sizeof(struct queue));
    new_cell->x = x;
    new_cell->y = y;
    new_cell->next = NULL;

    if (*head == NULL) {
        *head = new_cell;
    } else {
        struct queue *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_cell;
    }
}

// A function to remove a cell from the queue.
struct queue *dequeue(struct queue **head) {
    if (*head == NULL) {
        return NULL;
    }

    struct queue *removed_cell = *head;
    *head = (*head)->next;
    free(removed_cell);

    return removed_cell;
}

// A function to check if a cell is valid.
bool is_valid(int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] != '#';
}

// A function to find the shortest path from the start to the end of the maze.
bool find_path(int start_x, int start_y, int end_x, int end_y) {
    // Create a queue to store the cells to be visited.
    struct queue *queue = NULL;

    // Add the start cell to the queue.
    enqueue(&queue, start_x, start_y);

    // Mark the start cell as visited.
    maze[start_y][start_x] = 'V';

    // While the queue is not empty, continue searching for the end cell.
    while (queue != NULL) {
        // Get the next cell from the queue.
        struct queue *current_cell = dequeue(&queue);

        // If the current cell is the end cell, we have found the shortest path.
        if (current_cell->x == end_x && current_cell->y == end_y) {
            return true;
        }

        // Otherwise, continue searching for the end cell by checking the adjacent cells.
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                // Make sure the adjacent cell is valid.
                if (is_valid(current_cell->x + i, current_cell->y + j)) {
                    // Mark the adjacent cell as visited.
                    maze[current_cell->y + j][current_cell->x + i] = 'V';

                    // Add the adjacent cell to the queue.
                    enqueue(&queue, current_cell->x + i, current_cell->y + j);
                }
            }
        }
    }

    // If we have not found the end cell, no path exists.
    return false;
}

// A function to print the maze.
void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Find the coordinates of the start and end points of the maze.
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[i][j] == 'S') {
                start_x = j;
                start_y = i;
            } else if (maze[i][j] == 'E') {
                end_x = j;
                end_y = i;
            }
        }
    }

    // Find the shortest path from the start to the end of the maze.
    bool path_found = find_path(start_x, start_y, end_x, end_y);

    // Print the maze with the shortest path highlighted.
    if (path_found) {
        printf("Shortest path found:\n");
        print_maze();
    } else {
        printf("No path found.\n");
    }

    return 0;
}