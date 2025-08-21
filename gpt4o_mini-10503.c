//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define WIDTH 21
#define HEIGHT 21

typedef enum { WALL, PATH } Cell;

Cell maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int startX, startY, exitX, exitY;

void initializeMaze();
void generateMaze(int x, int y);
void displayMaze();
void* asyncGenerator(void* arg);
void findPath(int x, int y);

int main() {
    srand(time(NULL));

    initializeMaze();
    
    pthread_t generator_thread;
    pthread_create(&generator_thread, NULL, asyncGenerator, NULL);
    
    // Allow generation to proceed for a while
    sleep(3);
    
    // Display the maze
    displayMaze();
    
    // Finding a path
    printf("Finding a path from Entrance to Exit...\n\n");
    findPath(startX, startY);

    pthread_join(generator_thread, NULL);
    return 0;
}

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
                visited[i][j] = 0;
            }
        }
    }
    startX = 1; startY = 1; // Starting point
    exitX = HEIGHT - 2; exitY = WIDTH - 2; // Exit point
    maze[startY][startX] = PATH;
    maze[exitY][exitX] = PATH;
}

void generateMaze(int x, int y) {
    static const int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    visited[y][x] = 1;

    for (int i = 0; i < 4; i++) {
        int dir = rand() % 4;
        int newX = x + directions[dir][0];
        int newY = y + directions[dir][1];
        int wallX = x + (newX - x) / 2;
        int wallY = y + (newY - y) / 2;

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && visited[newY][newX] == 0) {
            maze[wallY][wallX] = PATH;
            generateMaze(newX, newY);
        }
    }
}

void* asyncGenerator(void* arg) {
    generateMaze(startX, startY);
    return NULL;
}

void displayMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == startY && j == startX) {
                printf("S "); // Start
            } else if (i == exitY && j == exitX) {
                printf("E "); // Exit
            } else {
                printf("%c ", maze[i][j] == WALL ? '#' : ' ');
            }
        }
        printf("\n");
    }
}

void findPath(int x, int y) {
    if (x == exitX && y == exitY) {
        printf("Exit reached!\n");
        return;
    }
    
    // Mark this cell as visited
    visited[y][x] = 1;
    
    static const int directions[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
    
    for (int i = 0; i < 4; i++) {
        int dir = rand() % 4; // Randomly choose direction
        int newX = x + directions[dir][0];
        int newY = y + directions[dir][1];
        
        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && maze[newY][newX] == PATH && !visited[newY][newX]) {
            printf("Moving to (%d, %d)...\n", newX, newY);
            findPath(newX, newY);
            if (newX == exitX && newY == exitY) {
                return; // Exit found, backtrack
            }
        }
    }
    
    // Backtrack
    visited[y][x] = 0;
}