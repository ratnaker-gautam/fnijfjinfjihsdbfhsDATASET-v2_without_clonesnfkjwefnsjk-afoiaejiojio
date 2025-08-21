//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10
#define EMPTY ' '
#define PLAYER 'P'
#define EXIT 'E'
#define WALL '#'

char maze[SIZE][SIZE];
int playerX, playerY;
bool gameOver = false;

void initializeMaze() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 0 || j == 0 || i == SIZE - 1 || j == SIZE - 1) {
                maze[i][j] = WALL; // Boundary walls
            } else {
                maze[i][j] = (rand() % 5 == 0) ? WALL : EMPTY; // Random walls
            }
        }
    }
    // Set player position
    playerX = 1;
    playerY = 1;
    maze[playerX][playerY] = PLAYER;
    
    // Set exit position
    maze[SIZE - 2][SIZE - 2] = EXIT;
}

void drawMaze() {
    system("clear"); // Clear the console
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

bool movePlayer(int newX, int newY) {
    if (maze[newX][newY] == WALL) {
        return false; // Can't move through walls
    }
    maze[playerX][playerY] = EMPTY; // Clear old position
    playerX = newX; 
    playerY = newY;
    maze[playerX][playerY] = PLAYER; // Set new position
    return true;
}

bool checkExit() {
    return maze[playerX][playerY] == EXIT; // Check if player is at exit
}

void getInputAndMove() {
    char input;
    printf("Move (WASD): ");
    scanf(" %c", &input);

    switch (input) {
        case 'w': case 'W':
            movePlayer(playerX - 1, playerY);
            break;
        case 's': case 'S':
            movePlayer(playerX + 1, playerY);
            break;
        case 'a': case 'A':
            movePlayer(playerX, playerY - 1);
            break;
        case 'd': case 'D':
            movePlayer(playerX, playerY + 1);
            break;
        default:
            printf("Invalid input! Use W, A, S, D to move.\n");
            break;
    }
}

int main() {
    initializeMaze();
    
    while (!gameOver) {
        drawMaze();
        getInputAndMove();
        if (checkExit()) {
            gameOver = true;
            printf("Congratulations! You've escaped the maze!\n");
        }
    }
    
    return 0;
}