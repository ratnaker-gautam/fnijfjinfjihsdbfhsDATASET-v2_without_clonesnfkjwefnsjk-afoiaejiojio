//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dimensions of the maze
#define WIDTH 40
#define HEIGHT 20

// Possible directions to move
enum direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// The maze
int maze[HEIGHT][WIDTH];

// The player's position
int player_x, player_y;

// Stack of visited cells
int stack[WIDTH * HEIGHT];
int stack_top = -1;

// Shortcuts
#define push(x)   stack[++stack_top] = x
#define pop()    stack[stack_top--]
#define is_empty() (stack_top < 0)

// Function to create a new maze
void generate_maze() {
    // Initialize the maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1; // 1 represents a wall
        }
    }

    // Create a stack of visited cells
    push(0);

    // While the stack is not empty
    while (!is_empty()) {
        // Get the top of the stack
        int current_cell = pop();

        // Get the coordinates of the current cell
        int x = current_cell % WIDTH;
        int y = current_cell / WIDTH;

        // Mark the current cell as visited
        maze[y][x] = 0; // 0 represents a path

        // Get a list of unvisited neighbors
        int neighbors[4];
        int num_neighbors = 0;
        if (y > 0 && maze[y - 1][x] == 1) { neighbors[num_neighbors++] = current_cell - WIDTH; }
        if (x < WIDTH - 1 && maze[y][x + 1] == 1) { neighbors[num_neighbors++] = current_cell + 1; }
        if (y < HEIGHT - 1 && maze[y + 1][x] == 1) { neighbors[num_neighbors++] = current_cell + WIDTH; }
        if (x > 0 && maze[y][x - 1] == 1) { neighbors[num_neighbors++] = current_cell - 1; }

        // If there are unvisited neighbors
        if (num_neighbors > 0) {
            // Choose a random neighbor
            int random_neighbor = neighbors[rand() % num_neighbors];

            // Push the neighbor onto the stack
            push(random_neighbor);
        }
    }

    // Set the player's position
    player_x = 0;
    player_y = 0;
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#"); // Wall
            } else if (i == player_y && j == player_x) {
                printf("@"); // Player
            } else {
                printf(" "); // Path
            }
        }
        printf("\n");
    }
}

// Function to move the player
void move_player(enum direction direction) {
    switch (direction) {
        case NORTH:
            if (player_y > 0 && maze[player_y - 1][player_x] == 0) {
                player_y--;
            }
            break;
        case EAST:
            if (player_x < WIDTH - 1 && maze[player_y][player_x + 1] == 0) {
                player_x++;
            }
            break;
        case SOUTH:
            if (player_y < HEIGHT - 1 && maze[player_y + 1][player_x] == 0) {
                player_y++;
            }
            break;
        case WEST:
            if (player_x > 0 && maze[player_y][player_x - 1] == 0) {
                player_x--;
            }
            break;
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a new maze
    generate_maze();

    // Print the maze
    print_maze();

    // Get input from the user
    while (1) {
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                move_player(NORTH);
                break;
            case 'd':
                move_player(EAST);
                break;
            case 's':
                move_player(SOUTH);
                break;
            case 'a':
                move_player(WEST);
                break;
            case 'q':
                return 0;
        }

        // Print the maze
        print_maze();
    }

    return 0;
}