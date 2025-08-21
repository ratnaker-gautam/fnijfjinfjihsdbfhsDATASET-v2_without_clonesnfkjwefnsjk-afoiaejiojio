//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define PLAYER 'P'
#define GOAL 'G'

char maze[HEIGHT][WIDTH];
int playerX, playerY;

void initializeMaze();
void generateMaze();
void printMaze();
void movePlayer(char direction);
int isGoalReached();

int main() {
    srand(time(NULL));
    initializeMaze();
    generateMaze();

    while (1) {
        printMaze();
        if (isGoalReached()) {
            printf("Congratulations! You've reached the goal!\n");
            break;
        }
        char move;
        printf("Move (w/a/s/d to control, q to quit): ");
        scanf(" %c", &move);
        if (move == 'q') {
            printf("Exiting game. Goodbye!\n");
            break;
        }
        movePlayer(move);
    }

    return 0;
}

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL; // fill maze with walls
        }
    }

    // Starting position for the player
    playerX = 1; 
    playerY = 1;
    maze[playerY][playerX] = PLAYER;

    // Place a goal
    maze[HEIGHT - 2][WIDTH - 2] = GOAL;
}

void generateMaze() {
    // Simple maze generation algorithm
    for (int y = 1; y < HEIGHT - 1; y += 2) {
        for (int x = 1; x < WIDTH - 1; x += 2) {
            maze[y][x] = PATH; // carve out paths
            if (y + 1 < HEIGHT - 1 && x + 1 < WIDTH - 1 && rand() % 2) {
                maze[y + 1][x] = PATH; // vertical path
            } else {
                maze[y][x + 1] = PATH; // horizontal path
            }
        }
    }
}

void printMaze() {
    printf("\033[H\033[J"); // Clear the console (works in most terminals)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == playerX && y == playerY) {
                printf("%c", PLAYER);
            } else {
                printf("%c", maze[y][x]);
            }
        }
        printf("\n");
    }
}

void movePlayer(char direction) {
    maze[playerY][playerX] = PATH; // clear player position before moving

    if (direction == 'w' && playerY > 0 && maze[playerY - 1][playerX] != WALL) {
        playerY--;
    }
    else if (direction == 's' && playerY < HEIGHT - 1 && maze[playerY + 1][playerX] != WALL) {
        playerY++;
    }
    else if (direction == 'a' && playerX > 0 && maze[playerY][playerX - 1] != WALL) {
        playerX--;
    }
    else if (direction == 'd' && playerX < WIDTH - 1 && maze[playerY][playerX + 1] != WALL) {
        playerX++;
    }

    maze[playerY][playerX] = PLAYER; // update player position
}

int isGoalReached() {
    return playerX == WIDTH - 2 && playerY == HEIGHT - 2;
}