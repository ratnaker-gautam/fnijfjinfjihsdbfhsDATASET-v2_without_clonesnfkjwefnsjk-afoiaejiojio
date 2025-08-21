//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Maze Width (must be odd)
#define HEIGHT 21 // Maze Height (must be odd)

#define WALL '█' // Wall representation
#define PATH ' ' // Path representation

char maze[HEIGHT][WIDTH];

// Directions: Up, Down, Left, Right
int directions[4][2] = {
    {-2, 0}, // Up
    {2, 0},  // Down
    {0, -2}, // Left
    {0, 2}   // Right
};

// Function to check if a position is valid
int is_valid(int x, int y) {
    return x > 0 && x < HEIGHT && y > 0 && y < WIDTH;
}

// Function to randomize the direction order
void shuffle(int *arr) {
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = arr[i];
        arr[i] = arr[r];
        arr[r] = temp;
    }
}

// Recursive backtracking algorithm to generate the maze
void generate_maze(int x, int y) {
    maze[x][y] = PATH;

    int order[4] = {0, 1, 2, 3};
    shuffle(order); // Randomize the direction sequence

    for (int i = 0; i < 4; i++) {
        int new_x = x + directions[order[i]][0];
        int new_y = y + directions[order[i]][1];
        
        if (is_valid(new_x, new_y) && maze[new_x][new_y] == WALL) {
            maze[x + directions[order[i]][0] / 2][y + directions[order[i]][1] / 2] = PATH; // Remove wall
            generate_maze(new_x, new_y);
        }
    }
}

// Function to initialize the maze
void initialize_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL; // Fill the maze with walls
        }
    }
}

// Function to display the maze
void display_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    initialize_maze(); // Set up the maze
    generate_maze(1, 1); // Start generating from (1, 1)

    printf("Here's your procedurally generated maze!\n");
    display_maze(); // Show the finished maze

    return 0;
}