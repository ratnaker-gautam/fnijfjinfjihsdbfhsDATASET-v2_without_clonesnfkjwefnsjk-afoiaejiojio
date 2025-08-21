//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

void initializeMaze(char maze[HEIGHT][WIDTH]) {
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

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[] = {2, -2, 0, 0};
    int dy[] = {0, 0, 2, -2};
    int randOrder[4] = {0, 1, 2, 3};

    // Randomize directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = randOrder[i];
        randOrder[i] = randOrder[j];
        randOrder[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = randOrder[i];
        int nx = x + dx[dir], ny = y + dy[dir];
        
        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[y + dy[dir] / 2][x + dx[dir] / 2] = PATH; // Remove wall
            carvePath(maze, nx, ny);
        }
    }
}

void displayMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

void romanticMaze() {
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);

    srand(time(NULL));
    carvePath(maze, 1, 1);

    maze[1][1] = 'S'; // Start symbol
    maze[HEIGHT - 2][WIDTH - 2] = 'E'; // End symbol

    printf("A labyrinth of love awaits...\n\n");
    displayMaze(maze);

    printf("\nNavigate through the maze and find the heart...\n");
}

int main() {
    romanticMaze();
    return 0;
}