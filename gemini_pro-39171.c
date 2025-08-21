//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Maze dimensions
#define WIDTH 25
#define HEIGHT 25

// Maze data structure
char maze[HEIGHT][WIDTH];

// Stack for generating the maze
struct stack {
    int x, y;
    struct stack *next;
};

// Push a new element onto the stack
void push(struct stack **stack, int x, int y) {
    struct stack *new = malloc(sizeof(struct stack));
    new->x = x;
    new->y = y;
    new->next = *stack;
    *stack = new;
}

// Pop the top element from the stack
void pop(struct stack **stack) {
    if (*stack != NULL) {
        struct stack *next = (*stack)->next;
        free(*stack);
        *stack = next;
    }
}

// Generate a random maze using depth-first search
void generate_maze() {
    // Initialize the maze
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#';
        }
    }

    // Create the stack
    struct stack *stack = NULL;

    // Start at a random position
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // Push the starting position onto the stack
    push(&stack, x, y);

    // While the stack is not empty
    while (stack != NULL) {
        // Pop the top element from the stack
        pop(&stack);

        // Mark the current position as visited
        maze[y][x] = '.';

        // Get a list of possible directions to move
        int directions[4];
        directions[0] = x - 1; // West
        directions[1] = x + 1; // East
        directions[2] = y - 1; // North
        directions[3] = y + 1; // South

        // Shuffle the directions
        for (int i = 0; i < 4; i++) {
            int j = rand() % 4;
            int temp = directions[i];
            directions[i] = directions[j];
            directions[j] = temp;
        }

        // Try each direction until a valid move is found
        for (int i = 0; i < 4; i++) {
            int dx = directions[i];
            int dy = directions[i + 1];

            // Check if the move is valid
            if (dx >= 0 && dx < WIDTH && dy >= 0 && dy < HEIGHT && maze[dy][dx] == '#') {
                // Push the new position onto the stack
                push(&stack, dx, dy);

                // Move to the new position
                x = dx;
                y = dy;

                // Break out of the loop
                break;
            }
        }
    }
}

// Print the maze to the console
void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}