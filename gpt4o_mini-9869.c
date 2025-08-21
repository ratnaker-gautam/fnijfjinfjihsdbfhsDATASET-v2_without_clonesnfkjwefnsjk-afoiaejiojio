//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Directions - East, South, West, North
int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, 1, 0, -1};

// Maze grid
char maze[HEIGHT][WIDTH];

// Visited tracking
int visited[HEIGHT][WIDTH];

// Function to check if a cell is within the boundaries and not yet visited
int is_valid(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1 && !visited[y][x]);
}

// Recursive function to generate the maze
void generate_maze(int x, int y) {
    visited[y][x] = 1; // Mark as visited
    maze[y][x] = '.'; // Mark as path

    // Randomly shuffle the directions to make the maze more interesting
    int directions[4] = {0, 1, 2, 3};
    for (int i = 3; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[directions[i]] * 2;
        int ny = y + dy[directions[i]] * 2;

        if (is_valid(nx, ny)) {
            maze[y + dy[directions[i]]][x + dx[directions[i]]] = '.'; // Create passage
            generate_maze(nx, ny); // Recur
        }
    }
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == '\0')
                printf("#"); // Walls
            else
                printf("%c", maze[i][j]); // Paths
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Initialize the maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#'; // Fill with walls
            visited[i][j] = 0; // Mark all as unvisited
        }
    }

    // Start generating the maze from a random position
    int start_x = (rand() % (WIDTH / 2)) * 2 + 1;
    int start_y = (rand() % (HEIGHT / 2)) * 2 + 1;
    generate_maze(start_x, start_y);

    // Print the generated maze
    print_maze();

    return 0;
}