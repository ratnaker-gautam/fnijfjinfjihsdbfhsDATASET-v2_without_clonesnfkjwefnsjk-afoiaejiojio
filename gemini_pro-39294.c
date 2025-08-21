//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A maze is represented as a 2D array of characters
char maze[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '#', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// The size of the maze
#define MAZE_SIZE 10

// The starting position of the maze
int start_x = 1;
int start_y = 1;

// The ending position of the maze
int end_x = 8;
int end_y = 8;

// A stack is used to store the path through the maze
typedef struct {
    int x;
    int y;
} StackNode;

StackNode stack[MAZE_SIZE * MAZE_SIZE];
int stack_top = 0;

// Function to push a node onto the stack
void push(StackNode node) {
    stack[stack_top++] = node;
}

// Function to pop a node from the stack
StackNode pop() {
    return stack[--stack_top];
}

// Function to check if the stack is empty
bool is_stack_empty() {
    return stack_top == 0;
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find a path through the maze using a stack
bool find_path() {
    // Create a stack to store the path through the maze
    StackNode start_node = {start_x, start_y};
    push(start_node);

    // While the stack is not empty
    while (!is_stack_empty()) {
        // Pop the top node from the stack
        StackNode current_node = pop();

        // Check if the current node is the ending node
        if (current_node.x == end_x && current_node.y == end_y) {
            return true;
        }

        // Mark the current node as visited
        maze[current_node.x][current_node.y] = 'V';

        // Push the unvisited neighbors of the current node onto the stack
        if (current_node.x > 0 && maze[current_node.x - 1][current_node.y] == '.') {
            StackNode north_node = {current_node.x - 1, current_node.y};
            push(north_node);
        }
        if (current_node.y < MAZE_SIZE - 1 && maze[current_node.x][current_node.y + 1] == '.') {
            StackNode east_node = {current_node.x, current_node.y + 1};
            push(east_node);
        }
        if (current_node.x < MAZE_SIZE - 1 && maze[current_node.x + 1][current_node.y] == '.') {
            StackNode south_node = {current_node.x + 1, current_node.y};
            push(south_node);
        }
        if (current_node.y > 0 && maze[current_node.x][current_node.y - 1] == '.') {
            StackNode west_node = {current_node.x, current_node.y - 1};
            push(west_node);
        }
    }

    // No path was found
    return false;
}

int main() {
    // Print the maze before searching
    printf("Initial Maze:\n");
    print_maze();

    // Find a path through the maze
    bool path_found = find_path();

    // Print the maze after searching
    printf("\nFinal Maze:\n");
    print_maze();

    // Print whether a path was found or not
    if (path_found) {
        printf("\nA path was found through the maze.\n");
    } else {
        printf("\nNo path was found through the maze.\n");
    }

    return 0;
}