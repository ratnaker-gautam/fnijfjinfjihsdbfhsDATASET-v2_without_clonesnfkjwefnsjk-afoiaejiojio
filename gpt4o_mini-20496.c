//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

char maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];

typedef struct {
    int x;
    int y;
} Cell;

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
            visited[i][j] = false;
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void carvePath(int x, int y) {
    visited[y][x] = true;

    int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    for (int i = 0; i < 4; i++) {
        int randomIndex = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[randomIndex][0];
        directions[i][1] = directions[randomIndex][1];
        directions[randomIndex][0] = tempX;
        directions[randomIndex][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0] * 2;
        int ny = y + directions[i][1] * 2;

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && !visited[ny][nx]) {
            maze[y + directions[i][1]][x + directions[i][0]] = PATH;
            carvePath(nx, ny);
        }
    }
}

void* mazeThread(void* arg) {
    Cell* cell = (Cell*)arg;
    carvePath(cell->x, cell->y);
    free(cell);
    return NULL;
}

int main() {
    srand(time(NULL));
    initializeMaze();

    pthread_t thread;
    Cell* startCell = (Cell*)malloc(sizeof(Cell));
    startCell->x = 1;
    startCell->y = 1;

    if (pthread_create(&thread, NULL, mazeThread, startCell) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    pthread_join(thread, NULL);
    maze[1][0] = PATH; // Entrance
    maze[HEIGHT-2][WIDTH-1] = PATH; // Exit

    printMaze();
    return 0;
}