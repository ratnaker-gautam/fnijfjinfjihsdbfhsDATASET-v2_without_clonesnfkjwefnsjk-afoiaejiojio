//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 15

#define WALL '#'
#define SPACE ' '
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;   // Fill maze walls
            } else {
                maze[y][x] = SPACE;  // Fill open space
            }
            visited[y][x] = 0; // Mark as unvisited
        }
    }
}

void carvePath(int x, int y) {
    visited[y][x] = 1; // Mark the cell as visited

    // Directions: up, down, left, right
    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};
    
    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp_x = dx[i];
        int temp_y = dy[i];
        dx[i] = dx[j];
        dy[i] = dy[j];
        dx[j] = temp_x;
        dy[j] = temp_y;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + dx[i] * 2;
        int newY = y + dy[i] * 2;
        
        if (newX >= 1 && newX < WIDTH - 1 && newY >= 1 && newY < HEIGHT - 1 && !visited[newY][newX]) {
            maze[y + dy[i]][x + dx[i]] = SPACE;  // Carve the path
            carvePath(newX, newY);
        }
    }
}

void placeStartAndEnd() {
    maze[1][1] = START;
    maze[HEIGHT - 2][WIDTH - 2] = END;
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

void navigateMaze() {
    int x = 1, y = 1;
    char input;

    while (1) {
        system("clear");
        printMaze();
        printf("Use WASD to move (W=Up, S=Down, A=Left, D=Right). 'Q' to quit.\n");

        input = getchar();
        getchar(); // to consume newline

        if (input == 'W' || input == 'w') y--;
        else if (input == 'S' || input == 's') y++;
        else if (input == 'A' || input == 'a') x--;
        else if (input == 'D' || input == 'd') x++;
        else if (input == 'Q' || input == 'q') break;

        if (maze[y][x] == END) {
            system("clear");
            printMaze();
            printf("Congratulations! You've reached the end!\n");
            break;
        } else if (maze[y][x] != SPACE && maze[y][x] != START) {
            printf("You hit a wall! Try again.\n");
            usleep(1000 * 500); // Sleep for half a second
            if (maze[y][x] == WALL) {
                // Undo move
                if (input == 'W' || input == 'w') y++;
                else if (input == 'S' || input == 's') y--;
                else if (input == 'A' || input == 'a') x++;
                else if (input == 'D' || input == 'd') x--;
            }
        }
    }
}

int main() {
    srand(time(0)); // Seed random number generator
    initializeMaze();
    carvePath(1, 1);
    placeStartAndEnd();
    navigateMaze();
    return 0;
}