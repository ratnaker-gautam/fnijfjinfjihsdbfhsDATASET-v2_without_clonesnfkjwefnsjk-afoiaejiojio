//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

#define HEIGHT 10
#define WIDTH 10
#define TREASURE 'T'
#define PLAYER 'P'
#define ENEMY 'E'
#define EMPTY '.'
#define WALL '#'

char maze[HEIGHT][WIDTH];
int playerX, playerY;
int treasuresCollected = 0;
bool gameOver = false;

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = EMPTY;
            }
        }
    }

    // Place treasures
    for (int i = 0; i < 3; i++) {
        int x = rand() % (HEIGHT - 2) + 1;
        int y = rand() % (WIDTH - 2) + 1;
        if (maze[x][y] == EMPTY)
            maze[x][y] = TREASURE;
    }

    // Place enemies
    for (int i = 0; i < 2; i++) {
        int x = rand() % (HEIGHT - 2) + 1;
        int y = rand() % (WIDTH - 2) + 1;
        if (maze[x][y] == EMPTY)
            maze[x][y] = ENEMY;
    }

    // Initialize player position
    playerX = 1;
    playerY = 1;
    maze[playerX][playerY] = PLAYER;
}

void displayMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("Treasures Collected: %d\n", treasuresCollected);
    if (gameOver) {
        printf("Game Over!\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (maze[newX][newY] != WALL) {
        if (maze[newX][newY] == TREASURE) {
            treasuresCollected++;
            maze[newX][newY] = EMPTY;  // Collect the treasure
        }
        if (maze[newX][newY] == ENEMY) {
            gameOver = true;  // Player encounters an enemy
        }
        maze[playerX][playerY] = EMPTY;  // Remove player from old position
        playerX = newX;
        playerY = newY;
        maze[playerX][playerY] = PLAYER;  // Place player at new position
    }
}

void enemyMovement() {
    // Move enemies randomly
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (maze[i][j] == ENEMY) {
                int direction = rand() % 4;  // 0=up, 1=down, 2=left, 3=right
                int newX = i, newY = j;
                switch (direction) {
                    case 0: newX = i - 1; break; // Up
                    case 1: newX = i + 1; break; // Down
                    case 2: newY = j - 1; break; // Left
                    case 3: newY = j + 1; break; // Right
                }
                
                if (maze[newX][newY] == EMPTY) {
                    maze[i][j] = EMPTY;
                    maze[newX][newY] = ENEMY;
                }
            }
        }
    }
}

int main() {
    srand(time(0));
    initializeMaze();
    
    while (!gameOver) {
        system("clear");  // Clear the terminal for better display
        displayMaze();
        
        char move;
        printf("Move (WASD): ");
        scanf(" %c", &move);

        switch (move) {
            case 'w': movePlayer(-1, 0); break; // Up
            case 's': movePlayer(1, 0); break;  // Down
            case 'a': movePlayer(0, -1); break; // Left
            case 'd': movePlayer(0, 1); break;  // Right
            default: printf("Invalid move! Use W (up), A (left), S (down), D (right).\n"); break;
        }
        
        enemyMovement();
    }
    
    displayMaze();  // Final display
    return 0;
}