//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER '@'
#define GHOST 'G'
#define EXIT 'E'

char maze[HEIGHT][WIDTH] = {
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL},
    {WALL, EMPTY, EMPTY, WALL, EMPTY, EMPTY, EMPTY, WALL, EMPTY, WALL},
    {WALL, EMPTY, WALL, WALL, WALL, EMPTY, WALL, WALL, EMPTY, WALL},
    {WALL, EMPTY, WALL, EXIT, WALL, EMPTY, EMPTY, EMPTY, EMPTY, WALL},
    {WALL, EMPTY, EMPTY, WALL, WALL, WALL, WALL, WALL, EMPTY, WALL},
    {WALL, WALL, WALL, WALL, EMPTY, EMPTY, EMPTY, WALL, EMPTY, WALL},
    {WALL, EMPTY, WALL, WALL, WALL, WALL, EMPTY, WALL, EMPTY, WALL},
    {WALL, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, WALL, EMPTY, WALL},
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL},
    {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL}
};

int playerX = 1, playerY = 1;
int ghostX, ghostY;
int timeLeft = 30; // seconds
int ghostsEnabled = 1;

void clearScreen() {
    printf("\033[H\033[J");
}

void drawMaze() {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerY && j == playerX) {
                printf("%c", PLAYER);
            } else if (i == ghostY && j == ghostX && ghostsEnabled) {
                printf("%c", GHOST);
            } else {
                printf("%c", maze[i][j]);
            }
        }
        printf("\n");
    }
}

void placeGhost() {
    srand(time(NULL));
    while (1) {
        ghostX = rand() % (WIDTH - 2) + 1; // to avoid walls
        ghostY = rand() % (HEIGHT - 2) + 1; // to avoid walls
        if (maze[ghostY][ghostX] == EMPTY) break; // place only on empty spaces
    }
}

int movePlayer(int dx, int dy) {
    if (maze[playerY + dy][playerX + dx] != WALL) {
        playerX += dx;
        playerY += dy;

        if (playerX == ghostX && playerY == ghostY) {
            return -1; // Player got caught by the ghost
        }
        if (maze[playerY][playerX] == EXIT) {
            return 1; // Player found the exit
        }
    }
    return 0; // Normal move
}

void timer() {
    while (timeLeft > 0) {
        sleep(1);
        timeLeft--;
    }
    ghostsEnabled = 0; // Disable ghosts after the time is up
}

int main() {
    char move;
    int result;

    placeGhost();
    
    printf("Welcome to The Haunted Maze!\n");
    printf("You have %d seconds to find the exit (E). Avoid the ghost (G)!\n", timeLeft);
    
    if (fork() == 0) {
        timer();
        exit(0);
    }

    while (timeLeft > 0 && ghostsEnabled) {
        drawMaze();
        printf("Time left: %d seconds\n", timeLeft);
        printf("Move (w=up, a=left, s=down, d=right): ");
        move = getchar();
        getchar(); // consume new line

        switch (move) {
            case 'w': result = movePlayer(0, -1); break;
            case 'a': result = movePlayer(-1, 0); break;
            case 's': result = movePlayer(0, 1); break;
            case 'd': result = movePlayer(1, 0); break;
            default: printf("Invalid move!\n"); continue;
        }

        if (result == -1) {
            printf("Oh no! You were caught by a ghost!\n");
            break;
        } else if (result == 1) {
            printf("Congratulations! You found the exit!\n");
            break;
        }
    }

    if (timeLeft <= 0) {
        printf("Time's up! The ghosts have taken over!\n");
    }

    return 0;
}