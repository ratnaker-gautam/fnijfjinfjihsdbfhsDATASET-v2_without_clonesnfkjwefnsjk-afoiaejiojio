//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y % 2 == 0 || x % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
                visited[y][x] = 0;
            }
        }
    }
}

void carvePath(int x, int y) {
    visited[y][x] = 1;

    int directions[4][2] = {
        {2, 0},  // right
        {0, 2},  // down
        {-2, 0}, // left
        {0, -2}  // up
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];
        int newX = x + dx;
        int newY = y + dy;

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && !visited[newY][newX]) {
            maze[y + dy / 2][x + dx / 2] = PATH; // carve a path
            carvePath(newX, newY);
        }
    }
}

void printMaze() {
    system("clear"); // Use "cls" for Windows
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

void placeStartAndEnd() {
    maze[1][1] = START; // Set start point
    maze[HEIGHT - 2][WIDTH - 2] = END; // Set end point
}

int main() {
    // Seed random number generation
    srand(time(NULL));

    // Initialize maze, carve paths, and print
    initializeMaze();
    carvePath(1, 1); // Start carving from (1, 1)
    placeStartAndEnd();
    printMaze();

    // Optional: Enter a loop to keep displaying until user decides
    char input;
    while (1) {
        printf("Press any key to regenerate the maze or 'q' to quit...\n");
        input = getchar();
        if (input == 'q') {
            break;
        }
        initializeMaze();
        carvePath(1, 1);
        placeStartAndEnd();
        printMaze();
        while(getchar() != '\n'); // Consume newline
    }
    
    return 0;
}