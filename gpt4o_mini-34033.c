//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '*'
#define SPACE ' '
#define PATH ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Position;

char maze[HEIGHT][WIDTH];

// Function prototypes
void initializeMaze();
void printMaze();
void generateMaze(Position start, Position end);
void carvePath(int x, int y);
int isValidMove(int x, int y);
void putCheeseInMaze();
void tickleCheese();

int main() {
    srand(time(NULL));
    
    initializeMaze();
    
    Position start = {1, 1}; // Start position
    Position end = {HEIGHT - 2, WIDTH - 2}; // End position
    
    maze[start.y][start.x] = START;
    maze[end.y][end.x] = END;
    
    generateMaze(start, end);
    putCheeseInMaze();
    
    printMaze();
    
    return 0;
}

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                maze[y][x] = WALL; // Create walls
            } else {
                maze[y][x] = SPACE; // Empty space
            }
        }
    }
}

void printMaze() {
    printf("Maze:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

void generateMaze(Position start, Position end) {
    carvePath(start.x, start.y);
}

void carvePath(int x, int y) {
    int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    for (int i = 0; i < 4; i++) {
        int randIdx = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[randIdx][0];
        directions[i][1] = directions[randIdx][1];
        directions[randIdx][0] = temp[0];
        directions[randIdx][1] = temp[1];
    }
    
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        if (isValidMove(newX, newY)) {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = SPACE; // Remove wall
            maze[newY][newX] = SPACE; // Carve out new path
            carvePath(newX, newY); // Recursively carve paths
        }
    }
}

int isValidMove(int x, int y) {
    return (x > 0 && y > 0 && x < WIDTH - 1 && y < HEIGHT - 1 && maze[y][x] == SPACE);
}

void putCheeseInMaze() {
    int cheeseX = rand() % (WIDTH - 2) + 1; // Get random position for cheese
    int cheeseY = rand() % (HEIGHT - 2) + 1;

    if (maze[cheeseY][cheeseX] == SPACE) {
        maze[cheeseY][cheeseX] = 'C'; // Place cheese
        printf("Cheese has been placed at (%d, %d)! But beware, it may emit a smell...\n", cheeseX, cheeseY);
        tickleCheese();
    } else {
        putCheeseInMaze(); // Try again if the position is not empty
    }
}

void tickleCheese() {
    printf("Tickle, tickle, little cheese! Wishing for a mouse to come feast!\n");
}