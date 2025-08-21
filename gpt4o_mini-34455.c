//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Point;

#define MAX_STACK_SIZE (WIDTH * HEIGHT)

typedef struct {
    Point stack[MAX_STACK_SIZE];
    int top;
} Stack;

void initStack(Stack* s) {
    s->top = -1;
}

void push(Stack* s, Point p) {
    if (s->top < MAX_STACK_SIZE - 1) {
        s->stack[++(s->top)] = p;
    }
}

Point pop(Stack* s) {
    return s->stack[(s->top)--];
}

int isEmpty(Stack* s) {
    return s->top == -1;
}

int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            maze[y][x] = 1; // Wall
            visited[y][x] = 0; // Unvisited
        }
    }
}

void carvePath(int x, int y) {
    visited[y][x] = 1;
    maze[y][x] = 0; // Clear the wall

    int directions[4][2] = {
        {0, -1}, // Up
        {1, 0},  // Right
        {0, 1},  // Down
        {-1, 0}  // Left
    };

    // Randomize directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int tempX = directions[r][0];
        int tempY = directions[r][1];
        directions[r][0] = directions[i][0];
        directions[r][1] = directions[i][1];
        directions[i][0] = tempX;
        directions[i][1] = tempY;
    }

    for (int i = 0; i < 4; ++i) {
        int nx = x + directions[i][0] * 2;
        int ny = y + directions[i][1] * 2;

        if (nx >= 0 && ny >= 0 && nx < WIDTH && ny < HEIGHT && !visited[ny][nx]) {
            maze[y + directions[i][1]][x + directions[i][0]] = 0; // Clear neighbor wall
            carvePath(nx, ny);
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (maze[y][x] == 1) {
                printf("█"); // Wall
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    initializeMaze();
    
    // Start carving path from a random position
    int startX = 1;
    int startY = 1;
    carvePath(startX, startY);
    
    // Print the generated maze
    printMaze();
    
    return 0;
}