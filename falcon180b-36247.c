//Falcon-180B DATASET v1.0 Category: Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void generateMaze(char maze[20][20], int startX, int startY) {
    int x, y;
    for (x = 0; x < 20; x++) {
        for (y = 0; y < 20; y++) {
            maze[x][y] = 'X';
        }
    }
    maze[startX][startY] = 'S';
    maze[19 - startX][19 - startY] = 'E';
}

void printMaze(char maze[20][20]) {
    int x, y;
    for (x = 0; x < 20; x++) {
        for (y = 0; y < 20; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

int movePlayer(char maze[20][20], Point player, char direction) {
    int newX, newY;
    switch (direction) {
        case 'W':
            newX = player.x - 1;
            break;
        case 'A':
            newY = player.y - 1;
            break;
        case 'S':
            newX = player.x + 1;
            break;
        case 'D':
            newY = player.y + 1;
            break;
        default:
            return 0;
    }
    if (maze[newX][newY] == 'X') {
        return 0;
    } else if (maze[newX][newY] == 'E') {
        return 1;
    }
    player.x = newX;
    player.y = newY;
    return 0;
}

int main() {
    srand(time(NULL));
    char maze[20][20];
    Point player = {0, 0};
    generateMaze(maze, player.x, player.y);
    int gameOver = 0;
    while (!gameOver) {
        printMaze(maze);
        char input;
        scanf("%c", &input);
        if (movePlayer(maze, player, input)) {
            printf("You win!\n");
            gameOver = 1;
        }
    }
    return 0;
}