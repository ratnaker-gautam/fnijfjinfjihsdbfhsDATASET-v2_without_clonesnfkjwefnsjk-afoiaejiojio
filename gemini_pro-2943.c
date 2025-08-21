//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// The maze represented as a 2D array of characters
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', ' ', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', ' ', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// The starting and ending coordinates of the maze
int start_x = 1;
int start_y = 1;
int end_x = 8;
int end_y = 8;

// A stack to store the coordinates of the path
int path[MAZE_HEIGHT * MAZE_WIDTH][2];
int path_size = 0;

// A queue to store the coordinates of the cells to be visited
int queue[MAZE_HEIGHT * MAZE_WIDTH][2];
int queue_size = 0;

// Function to push coordinates onto the stack
void push(int x, int y) {
    path[path_size][0] = x;
    path[path_size][1] = y;
    path_size++;
}

// Function to pop coordinates from the stack
void pop(int *x, int *y) {
    path_size--;
    *x = path[path_size][0];
    *y = path[path_size][1];
}

// Function to enqueue coordinates into the queue
void enqueue(int x, int y) {
    queue[queue_size][0] = x;
    queue[queue_size][1] = y;
    queue_size++;
}

// Function to dequeue coordinates from the queue
void dequeue(int *x, int *y) {
    queue_size--;
    *x = queue[queue_size][0];
    *y = queue[queue_size][1];
}

// Function to check if a cell is valid
bool is_valid(int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] != '#';
}

// Function to find a path through the maze using BFS
bool find_path() {
    // Initialize the queue with the starting coordinates
    enqueue(start_x, start_y);

    // While the queue is not empty
    while (queue_size > 0) {
        // Dequeue the next coordinates from the queue
        int x, y;
        dequeue(&x, &y);

        // If the current coordinates are the ending coordinates, return true
        if (x == end_x && y == end_y) {
            return true;
        }

        // Mark the current coordinates as visited
        maze[y][x] = '.';

        // Enqueue all valid adjacent coordinates
        if (is_valid(x + 1, y)) {
            enqueue(x + 1, y);
        }
        if (is_valid(x - 1, y)) {
            enqueue(x - 1, y);
        }
        if (is_valid(x, y + 1)) {
            enqueue(x, y + 1);
        }
        if (is_valid(x, y - 1)) {
            enqueue(x, y - 1);
        }
    }

    // If the queue is empty, return false
    return false;
}

// Function to print the path through the maze
void print_path() {
    // Initialize the stack with the ending coordinates
    push(end_x, end_y);

    // While the stack is not empty
    while (path_size > 0) {
        // Pop the next coordinates from the stack
        int x, y;
        pop(&x, &y);

        // Print the coordinates
        printf("(%d, %d)\n", x, y);
    }
}

// Main function
int main() {
    // Find a path through the maze
    bool found_path = find_path();

    // If a path was found, print it
    if (found_path) {
        printf("Path found:\n");
        print_path();
    } else {
        printf("No path found.\n");
    }

    return 0;
}