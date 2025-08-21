//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'

typedef struct {
    int x;
    int y;
} Position;

char maze[MAZE_HEIGHT][MAZE_WIDTH];
Position playerPos;

void initializeMaze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = EMPTY;
            }
        }
    }
}

void createMaze() {
    srand(time(NULL));
    for (int i = 1; i < MAZE_HEIGHT - 1; i += 2) {
        for (int j = 1; j < MAZE_WIDTH - 1; j += 2) {
            maze[i][j] = EMPTY;
            // Randomly break walls around the current position
            int direction = rand() % 4;
            switch (direction) {
                case 0: // Up
                    if (i - 1 > 0) maze[i - 1][j] = EMPTY;
                    break;
                case 1: // Down
                    if (i + 1 < MAZE_HEIGHT - 1) maze[i + 1][j] = EMPTY;
                    break;
                case 2: // Left
                    if (j - 1 > 0) maze[i][j - 1] = EMPTY;
                    break;
                case 3: // Right
                    if (j + 1 < MAZE_WIDTH - 1) maze[i][j + 1] = EMPTY;
                    break;
            }
        }
    }
}

void placePlayer() {
    playerPos.x = 1;
    playerPos.y = 1;
    maze[playerPos.y][playerPos.x] = PLAYER;
}

void displayMaze() {
    printf("Post-Apocalyptic Maze:\n");
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

bool movePlayer(int dx, int dy) {
    int newX = playerPos.x + dx;
    int newY = playerPos.y + dy;

    if (newX >= 0 && newX < MAZE_WIDTH && newY >= 0 && newY < MAZE_HEIGHT && maze[newY][newX] != WALL) {
        maze[playerPos.y][playerPos.x] = EMPTY; // Clear current position
        playerPos.x = newX;
        playerPos.y = newY;
        maze[playerPos.y][playerPos.x] = PLAYER; // Set new position
        return true;
    }
    return false;
}

void cleanup() {
    maze[playerPos.y][playerPos.x] = EMPTY; // Clean up player position
}

int main() {
    initializeMaze();
    createMaze();
    placePlayer();
    char input;

    while (true) {
        displayMaze();
        printf("Move (w/a/s/d) or quit (q): ");
        input = getchar();
        getchar(); // Consume newline

        if (input == 'w') movePlayer(0, -1);
        else if (input == 's') movePlayer(0, 1);
        else if (input == 'a') movePlayer(-1, 0);
        else if (input == 'd') movePlayer(1, 0);
        else if (input == 'q') break;

        system("clear"); // Clear the screen for better display in terminal
    }

    cleanup();
    printf("Thank you for playing the post-apocalyptic maze!\n");
    return 0;
}