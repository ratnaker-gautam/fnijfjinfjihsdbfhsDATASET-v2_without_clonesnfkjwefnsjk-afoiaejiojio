//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// The maze layout, 0 represents open space, 1 represents a wall
int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 1, 0, 1, 1, 0, 1},
    {1, 1, 0, 1, 1, 0, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 1, 1},
    {1, 0, 1, 1, 0, 1, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// The coordinates of the starting and ending points
int start_x = 1;
int start_y = 1;
int end_x = 8;
int end_y = 8;

// A queue to store the cells to be visited
typedef struct QueueCell {
    int x;
    int y;
} QueueCell;

QueueCell queue[MAZE_WIDTH * MAZE_HEIGHT];
int queue_front = 0;
int queue_rear = 0;

// A stack to store the path from the starting point to the ending point
typedef struct StackCell {
    int x;
    int y;
} StackCell;

StackCell stack[MAZE_WIDTH * MAZE_HEIGHT];
int stack_top = 0;

// Enqueue a cell into the queue
void enqueue(int x, int y) {
    queue[queue_rear].x = x;
    queue[queue_rear].y = y;
    queue_rear++;
}

// Dequeue a cell from the queue
QueueCell dequeue() {
    QueueCell cell = queue[queue_front];
    queue_front++;
    return cell;
}

// Push a cell onto the stack
void push(int x, int y) {
    stack[stack_top].x = x;
    stack[stack_top].y = y;
    stack_top++;
}

// Pop a cell from the stack
StackCell pop() {
    stack_top--;
    return stack[stack_top];
}

// Check if a cell is valid and not visited
bool is_valid_and_unvisited(int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] == 0;
}

// Find the shortest path from the starting point to the ending point using a breadth-first search
bool find_path() {
    // Initialize the visited array
    bool visited[MAZE_HEIGHT][MAZE_WIDTH];
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            visited[i][j] = false;
        }
    }

    // Enqueue the starting point
    enqueue(start_x, start_y);

    // While the queue is not empty
    while (queue_front != queue_rear) {
        // Dequeue the first cell from the queue
        QueueCell cell = dequeue();

        // If the cell is the ending point, return true
        if (cell.x == end_x && cell.y == end_y) {
            return true;
        }

        // Mark the cell as visited
        visited[cell.y][cell.x] = true;

        // Enqueue the adjacent cells
        if (is_valid_and_unvisited(cell.x - 1, cell.y)) {
            enqueue(cell.x - 1, cell.y);
        }
        if (is_valid_and_unvisited(cell.x + 1, cell.y)) {
            enqueue(cell.x + 1, cell.y);
        }
        if (is_valid_and_unvisited(cell.x, cell.y - 1)) {
            enqueue(cell.x, cell.y - 1);
        }
        if (is_valid_and_unvisited(cell.x, cell.y + 1)) {
            enqueue(cell.x, cell.y + 1);
        }
    }

    // If the queue is empty, return false
    return false;
}

// Print the maze with the path from the starting point to the ending point
void print_maze() {
    // Find the path from the starting point to the ending point
    if (find_path()) {
        // Push the ending point onto the stack
        push(end_x, end_y);

        // While the stack is not empty
        while (stack_top != 0) {
            // Pop the first cell from the stack
            StackCell cell = pop();

            // Mark the cell as part of the path
            maze[cell.y][cell.x] = 2;

            // Push the adjacent cells onto the stack
            if (is_valid_and_unvisited(cell.x - 1, cell.y)) {
                push(cell.x - 1, cell.y);
            }
            if (is_valid_and_unvisited(cell.x + 1, cell.y)) {
                push(cell.x + 1, cell.y);
            }
            if (is_valid_and_unvisited(cell.x, cell.y - 1)) {
                push(cell.x, cell.y - 1);
            }
            if (is_valid_and_unvisited(cell.x, cell.y + 1)) {
                push(cell.x, cell.y + 1);
            }
        }
    }

    // Print the maze
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else if (maze[i][j] == 1) {
                printf("#");
            } else if (maze[i][j] == 2) {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    // Print the maze
    print_maze();

    return 0;
}