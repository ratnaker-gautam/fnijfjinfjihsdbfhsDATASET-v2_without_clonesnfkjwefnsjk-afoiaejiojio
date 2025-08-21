//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '█'
#define SPACE ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int direction;
} Cell;

int maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = (x % 2 == 0 || y % 2 == 0) ? WALL : SPACE;
        }
    }
}

bool isValid(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

void generateMaze() {
    // Directions: north, south, east, west
    const int dx[4] = {0, 0, 1, -1};
    const int dy[4] = {-1, 1, 0, 0};
    bool visited[HEIGHT][WIDTH] = {false};

    Cell stack[WIDTH * HEIGHT];
    int stackSize = 0;

    Position start = {1, 1};
    stack[stackSize++] = (Cell) {start, 0};
    visited[start.y][start.x] = true;

    while (stackSize > 0) {
        Cell current = stack[--stackSize];
        int x = current.position.x;
        int y = current.position.y;

        int dir = rand() % 4;
        int count = 0;

        for (int i = 0; i < 4; i++) {
            int nextDir = (dir + i) % 4;

            int nx = x + dx[nextDir] * 2;
            int ny = y + dy[nextDir] * 2;

            if (isValid(nx, ny) && !visited[ny][nx]) {
                maze[y + dy[nextDir]][x + dx[nextDir]] = SPACE;
                maze[ny][nx] = SPACE;

                stack[stackSize++] = (Cell) {{nx, ny}, 0};
                visited[ny][nx] = true;
            }

            count++;
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initializeMaze();
    generateMaze();
    printMaze();
    return 0;
}