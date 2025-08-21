//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 5

void createMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int checkExit(int x, int y);

int main() {
    char maze[ROWS][COLS];
    createMaze(maze);
    printMaze(maze);

    int playerX = 0, playerY = 0;
    while (1) {
        system("clear");
        printMaze(maze);
        printf("Player at (%d,%d)\n", playerX, playerY);
        int move = getchar();
        if (move == 'w' && playerY > 0 && maze[playerY-1][playerX]!= '#') {
            playerY--;
        } else if (move =='s' && playerY < ROWS-1 && maze[playerY+1][playerX]!= '#') {
            playerY++;
        } else if (move == 'a' && playerX > 0 && maze[playerY][playerX-1]!= '#') {
            playerX--;
        } else if (move == 'd' && playerX < COLS-1 && maze[playerY][playerX+1]!= '#') {
            playerX++;
        }
        if (checkExit(playerX, playerY)) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}

void createMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }

    // Set start and exit points
    maze[0][0] = '.';
    maze[ROWS-1][COLS-1] = 'E';
}

void printMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (y = 0; y < ROWS; y++) {
        for (x = 0; x < COLS; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    return x == COLS-1 && y == ROWS-1;
}