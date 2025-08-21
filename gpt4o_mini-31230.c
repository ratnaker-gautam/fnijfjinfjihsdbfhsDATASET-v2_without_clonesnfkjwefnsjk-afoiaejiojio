//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Directions for maze generation: N, S, E, W
const int dirX[] = {0, 0, 1, -1};
const int dirY[] = {1, -1, 0, 0};

// The "main character", aka the maze grid
char maze[HEIGHT][WIDTH];

// Function to initialize the maze to its happy default state
void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#'; // The wall of doom!
        }
    }
}

// Check if the next cell is valid for visiting
int isValid(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1 && maze[y][x] == '#');
}

// Recursive function to generate the maze
void generateMaze(int x, int y) {
    int dir[4] = {0, 1, 2, 3}; // Directions to choose from
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4; // Pick a random direction like lottery!
        int temp = dir[i];
        dir[i] = dir[j];
        dir[j] = temp; // Shuffle directions. It's like dancing with code!

    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dirX[dir[i]] * 2;
        int ny = y + dirY[dir[i]] * 2;

        if (isValid(nx, ny)) {
            maze[ny][nx] = ' '; // You've earned your freedom, space!
            maze[y + dirY[dir[i]]][x + dirX[dir[i]]] = ' '; // Removing wall, making room for activities
            generateMaze(nx, ny); // Go on, explore more until someone says "STOP!"
        }
    }
}

// Function to print the maze
void printMaze() {
    printf("Here's your confusing maze, good luck escaping:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n'); // New line, don't let the maze swallow you whole!
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness! The fun kind, not the scary kind.
    initializeMaze(); // Starting to build the walls of Jericho or of a maze, same difference.
    maze[1][1] = ' '; // Little start space, congratulations you're alive!

    generateMaze(1, 1); // Start the mysterious journey into the unknown!

    printMaze(); // Reveal the maze, like a magician taking off their top hat!

    return 0; // The end! Or is it the beginning of your wild maze adventures?
}