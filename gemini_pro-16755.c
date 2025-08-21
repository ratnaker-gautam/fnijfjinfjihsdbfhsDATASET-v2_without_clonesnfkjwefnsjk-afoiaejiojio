//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Define the size of the maze
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze itself
int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the starting and ending points of the maze
int start_x = 1;
int start_y = 1;
int end_x = 8;
int end_y = 8;

// Define the directions that we can move in
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

// Define the queue that we will use to store the cells that we have visited
typedef struct {
    int x;
    int y;
} cell;

cell queue[MAZE_WIDTH * MAZE_HEIGHT];
int front = 0;
int rear = 0;

// Function to check if a cell is valid
int is_valid(int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] == 0;
}

// Function to add a cell to the queue
void enqueue(cell c) {
    queue[rear++] = c;
}

// Function to remove a cell from the queue
cell dequeue() {
    return queue[front++];
}

// Function to find the shortest path through the maze
int find_path() {
    // Initialize the queue with the starting cell
    enqueue((cell){start_x, start_y});

    // While the queue is not empty
    while (front != rear) {
        // Dequeue the next cell from the queue
        cell c = dequeue();

        // Check if the cell is the ending cell
        if (c.x == end_x && c.y == end_y) {
            return 1;
        }

        // For each of the four directions
        for (int i = 0; i < 4; i++) {
            // Calculate the coordinates of the next cell in that direction
            int nx = c.x + dx[i];
            int ny = c.y + dy[i];

            // Check if the next cell is valid
            if (is_valid(nx, ny)) {
                // Add the next cell to the queue
                enqueue((cell){nx, ny});
            }
        }
    }

    // If the ending cell was not found, return 0
    return 0;
}

// Main function
int main() {
    // Find the shortest path through the maze
    int found = find_path();

    // If the path was found, print it out
    if (found) {
        printf("Path found:\n");
        for (int y = 0; y < MAZE_HEIGHT; y++) {
            for (int x = 0; x < MAZE_WIDTH; x++) {
                printf("%d ", maze[y][x]);
            }
            printf("\n");
        }
    } else {
        printf("No path found.\n");
    }

    return 0;
}