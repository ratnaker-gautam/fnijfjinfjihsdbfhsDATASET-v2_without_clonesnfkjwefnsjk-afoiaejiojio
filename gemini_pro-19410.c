//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Define the maze dimensions
#define WIDTH 10
#define HEIGHT 10

// Initialize the maze
char maze[HEIGHT][WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'}
};

// Define the explorer's starting position
int explorer_x = 1;
int explorer_y = 1;

// Function to print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the explorer can move in a given direction
int can_move(int x, int y, char direction) {
    switch (direction) {
        case 'U':
            return maze[y - 1][x] == '.';
        case 'D':
            return maze[y + 1][x] == '.';
        case 'L':
            return maze[y][x - 1] == '.';
        case 'R':
            return maze[y][x + 1] == '.';
    }
    return 0;
}

// Function to move the explorer in a given direction
void move_explorer(char direction) {
    switch (direction) {
        case 'U':
            explorer_y--;
            break;
        case 'D':
            explorer_y++;
            break;
        case 'L':
            explorer_x--;
            break;
        case 'R':
            explorer_x++;
            break;
    }
}

// Function to find the exit using a depth-first search
int find_exit() {
    // Stack to store the path
    int stack[WIDTH * HEIGHT];
    int stack_top = 0;

    // Push the starting point onto the stack
    stack[stack_top++] = explorer_y * WIDTH + explorer_x;

    // While the stack is not empty
    while (stack_top > 0) {
        // Pop the top element from the stack
        int pos = stack[--stack_top];
        int x = pos % WIDTH;
        int y = pos / WIDTH;

        // Check if the current position is the exit
        if (x == WIDTH - 2 && y == HEIGHT - 2) {
            return 1;
        }

        // Try to move in all four directions
        if (can_move(x, y, 'U')) {
            move_explorer('U');
            stack[stack_top++] = pos - WIDTH;
        } else if (can_move(x, y, 'D')) {
            move_explorer('D');
            stack[stack_top++] = pos + WIDTH;
        } else if (can_move(x, y, 'L')) {
            move_explorer('L');
            stack[stack_top++] = pos - 1;
        } else if (can_move(x, y, 'R')) {
            move_explorer('R');
            stack[stack_top++] = pos + 1;
        }
    }

    // No path found
    return 0;
}

int main() {
    // Print the initial maze
    print_maze();

    // Find the exit
    int found_exit = find_exit();

    // Print the final result
    if (found_exit) {
        printf("Explorer found the exit! Congratulations!\n");
    } else {
        printf("Explorer got lost in the maze! Game over :(\n");
    }

    return 0;
}