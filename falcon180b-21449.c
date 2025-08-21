//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void createMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int move(int x, int y, char direction, char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    createMaze(maze);

    int playerX = 0;
    int playerY = 0;

    while (1) {
        system("clear");
        printMaze(maze);

        char move;
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &move);

        int newX = playerX;
        int newY = playerY;

        if (move == 'w' && playerY > 0 && maze[playerY - 1][playerX]!= '#') {
            newY--;
        } else if (move == 'a' && playerX > 0 && maze[playerY][playerX - 1]!= '#') {
            newX--;
        } else if (move =='s' && playerY < ROWS - 1 && maze[playerY + 1][playerX]!= '#') {
            newY++;
        } else if (move == 'd' && playerX < COLS - 1 && maze[playerY][playerX + 1]!= '#') {
            newX++;
        } else {
            continue;
        }

        if (maze[newY][newX] == '#') {
            printf("You hit a wall!\n");
        } else {
            playerX = newX;
            playerY = newY;
        }
    }

    return 0;
}

void createMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and exit points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
}

void printMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int move(int x, int y, char direction, char maze[ROWS][COLS]) {
    if (direction == 'w') {
        y--;
    } else if (direction == 'a') {
        x--;
    } else if (direction =='s') {
        y++;
    } else if (direction == 'd') {
        x++;
    }

    if (maze[y][x] == '#') {
        return 0;
    } else {
        return 1;
    }
}