//Falcon-180B DATASET v1.0 Category: Game ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void generateMaze(char maze[10][10]);
int checkWin(char maze[10][10]);
void printMaze(char maze[10][10]);
int movePlayer(char maze[10][10], int x, int y, int direction);

int main() {
    srand(time(NULL));
    char maze[10][10];
    generateMaze(maze);
    int playerX = 0, playerY = 0;
    while (!checkWin(maze)) {
        system("clear"); // Clear the console
        printMaze(maze);
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                playerX--;
                playerY--;
                break;
            case 2:
                playerX++;
                playerY--;
                break;
            case 3:
                playerX++;
                playerY++;
                break;
            case 4:
                playerX--;
                playerY++;
                break;
            default:
                break;
        }
        playerX = (playerX + 10) % 10; // Wrap around the edges
        playerY = (playerY + 10) % 10;
        if (movePlayer(maze, playerX, playerY, choice)) {
            printf("You won!\n");
            break;
        }
    }
    return 0;
}

void generateMaze(char maze[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
    int startX, startY;
    do {
        startX = rand() % 10;
        startY = rand() % 10;
    } while (maze[startX][startY]!= '.');
    maze[startX][startY] = '@';
}

int checkWin(char maze[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (maze[i][j] == '@' && i == 9 && j == 9) {
                return 1;
            }
        }
    }
    return 0;
}

void printMaze(char maze[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int movePlayer(char maze[10][10], int x, int y, int direction) {
    int newX = x, newY = y;
    switch (direction) {
        case 1: // Up
            newY--;
            break;
        case 2: // Right
            newX++;
            break;
        case 3: // Down
            newY++;
            break;
        case 4: // Left
            newX--;
            break;
    }
    if (maze[newX][newY] == '.') {
        maze[x][y] = '.';
        maze[newX][newY] = '@';
        return 1;
    }
    return 0;
}