//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 100
#define HEIGHT 100

// Maze representation
char maze[WIDTH][HEIGHT];

// Directions
enum Direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Stack of visited cells
struct Stack {
    int x, y;
    struct Stack *next;
};

// Create a new stack node
struct Stack *new_stack_node(int x, int y) {
    struct Stack *node = malloc(sizeof(struct Stack));
    node->x = x;
    node->y = y;
    node->next = NULL;
    return node;
}

// Push a cell onto the stack
void push(struct Stack **head, int x, int y) {
    struct Stack *node = new_stack_node(x, y);
    node->next = *head;
    *head = node;
}

// Pop a cell from the stack
void pop(struct Stack **head) {
    if (*head == NULL) {
        return;
    }
    struct Stack *node = *head;
    *head = node->next;
    free(node);
}

// Get a random direction
enum Direction get_random_direction() {
    return rand() % 4;
}

// Is the given cell valid?
int is_valid_cell(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[x][y] == ' ';
}

// Generate the maze
void generate_maze() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the maze
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            maze[x][y] = '#';
        }
    }

    // Create the stack
    struct Stack *stack = NULL;

    // Start at a random cell
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // While the stack is not empty
    while (stack != NULL) {
        // Push the current cell onto the stack
        push(&stack, x, y);

        // Mark the current cell as visited
        maze[x][y] = ' ';

        // Get a random direction
        enum Direction direction = get_random_direction();

        // Try to move in the given direction
        switch (direction) {
            case NORTH:
                if (is_valid_cell(x, y - 1)) {
                    y--;
                }
                break;
            case EAST:
                if (is_valid_cell(x + 1, y)) {
                    x++;
                }
                break;
            case SOUTH:
                if (is_valid_cell(x, y + 1)) {
                    y++;
                }
                break;
            case WEST:
                if (is_valid_cell(x - 1, y)) {
                    x--;
                }
                break;
        }

        // If we cannot move in the given direction, pop the current cell from the stack
        if (!is_valid_cell(x, y)) {
            pop(&stack);
        }
    }

    // Add the entrance and exit
    maze[0][0] = 'S';
    maze[WIDTH - 1][HEIGHT - 1] = 'E';
}

// Print the maze
void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}