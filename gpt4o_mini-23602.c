//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

void initializeMaze(char maze[HEIGHT][WIDTH]);
void carveMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);
bool isInBounds(int x, int y);
bool isValidMove(char maze[HEIGHT][WIDTH], int x, int y);
void delay(int milliseconds);

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL));

    initializeMaze(maze);
    carveMaze(maze, 1, 1);  // Start carving the maze from point (1, 1)

    printf("\033[1;34mCyberpunk Maze Generator\033[0m\n");
    printf("↓ Enter the neon-lit depths below: ↓\n\n");
    printMaze(maze);
    
    printf("\n\033[1;33mNavigate the maze and survive...\033[0m\n");
    delay(3000);  // Pause for 3 seconds before the program exits

    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;  // Create walls
            } else {
                maze[y][x] = PATH;  // Create paths
            }
        }
    }
}

void carveMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = {{2, 0}, {-2, 0}, {0, 2}, {0, -2}};
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (isInBounds(newX, newY) && isValidMove(maze, newX, newY)) {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH;  // Remove wall
            maze[newY][newX] = PATH;  // Carve new path
            carveMaze(maze, newX, newY);  // Recursive call
        }
    }
}

bool isInBounds(int x, int y) {
    return x > 0 && x < WIDTH && y > 0 && y < HEIGHT;
}

bool isValidMove(char maze[HEIGHT][WIDTH], int x, int y) {
    return maze[y][x] == WALL;  // Return true if the space is a wall
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

void delay(int milliseconds) {
    usleep(milliseconds * 1000);  // Delay function using usleep
}