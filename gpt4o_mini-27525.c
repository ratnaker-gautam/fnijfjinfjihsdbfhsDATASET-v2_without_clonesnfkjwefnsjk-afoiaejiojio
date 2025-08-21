//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

typedef enum { WALL, PATH } Cell;

Cell maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

void carvePassages(Point current) {
    int dx[] = {2, -2, 0, 0};
    int dy[] = {0, 0, 2, -2};
    int directions[4] = {0, 1, 2, 3};

    // Shuffle directions for random passage generation
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int nx = current.x + dx[dir];
        int ny = current.y + dy[dir];

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == PATH) {
            // Carve a path between current and next cell
            maze[current.y + dy[dir] / 2][current.x + dx[dir] / 2] = PATH;
            maze[ny][nx] = PATH;
            carvePassages((Point){nx, ny});
        }
    }
}

void displayMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == WALL) {
                printf("##");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    initializeMaze();
    carvePassages((Point){1, 1});
    maze[1][1] = maze[HEIGHT - 2][WIDTH - 2] = PATH; // Ensure start and end points

    printf("Generated Maze:\n");
    displayMaze();

    return 0;
}