//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

typedef struct {
    int visited;
    int walls[4]; // 0=up, 1=right, 2=down, 3=left
} Cell;

Cell maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x].visited = 0;
            for (int i = 0; i < 4; i++) {
                maze[y][x].walls[i] = 1; // All walls present
            }
        }
    }
}

void removeWall(Point current, Point next) {
    if (current.x == next.x && current.y == next.y + 1) {
        maze[current.y][current.x].walls[0] = 0; // Up
        maze[next.y][next.x].walls[2] = 0; // Down
    } else if (current.x == next.x + 1 && current.y == next.y) {
        maze[current.y][current.x].walls[3] = 0; // Left
        maze[next.y][next.x].walls[1] = 0; // Right
    } else if (current.x == next.x && current.y + 1 == next.y) {
        maze[current.y][current.x].walls[2] = 0; // Down
        maze[next.y][next.x].walls[0] = 0; // Up
    } else if (current.x + 1 == next.x && current.y == next.y) {
        maze[current.y][current.x].walls[1] = 0; // Right
        maze[next.y][next.x].walls[3] = 0; // Left
    }
}

void generateMaze(Point current) {
    maze[current.y][current.x].visited = 1;

    Point neighbors[4];
    int count = 0;

    // Check each direction
    if (current.y > 1) neighbors[count++] = (Point){current.x, current.y - 2}; // Up
    if (current.x < WIDTH - 2) neighbors[count++] = (Point){current.x + 2, current.y}; // Right
    if (current.y < HEIGHT - 2) neighbors[count++] = (Point){current.x, current.y + 2}; // Down
    if (current.x > 1) neighbors[count++] = (Point){current.x - 2, current.y}; // Left

    // Shuffle neighbors to get random order
    for (int i = 0; i < count; i++) {
        int j = rand() % count;
        Point temp = neighbors[i];
        neighbors[i] = neighbors[j];
        neighbors[j] = temp;
    }

    for (int i = 0; i < count; i++) {
        Point next = neighbors[i];
        if (!maze[next.y][next.x].visited) {
            removeWall(current, next);
            generateMaze(next);
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 && y == 0) {
                printf("S "); // Starting Point
            } else if (x == WIDTH-1 && y == HEIGHT-1) {
                printf("E "); // Ending Point
            } else {
                printf(maze[y][x].walls[0] && maze[y][x].walls[1] ? "X " : ". ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initializeMaze();

    Point start = {1, 1};
    generateMaze(start);

    printMaze();

    return 0;
}