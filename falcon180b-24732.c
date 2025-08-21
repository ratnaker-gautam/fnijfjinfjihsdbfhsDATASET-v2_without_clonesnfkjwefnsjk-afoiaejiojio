//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void intro();
void createMap(int map[10][10]);
void printMap(int map[10][10]);
int movePlayer(int map[10][10], int x, int y, char direction);
int checkWin(int map[10][10]);

int main() {
    srand(time(0));
    int map[10][10];
    createMap(map);
    printf("\n");
    printMap(map);

    int playerX = 0;
    int playerY = 0;
    while (!checkWin(map)) {
        printf("\nYour current position is (%d,%d). Where would you like to move? ", playerX, playerY);
        char direction;
        scanf("%c", &direction);
        playerX = movePlayer(map, playerX, playerY, direction);
        playerY = movePlayer(map, playerY, playerX, direction);
    }
    printf("\nCongratulations! You have reached the end of the maze!");
    return 0;
}

void intro() {
    printf("\n");
    printf("Welcome to the Space Maze Adventure!\n");
    printf("You are a brave astronaut exploring a mysterious maze in space.\n");
    printf("Use the arrow keys to move around and try to find your way to the end.\n");
    printf("Good luck!");
    printf("\n");
}

void createMap(int map[10][10]) {
    int x, y;
    for (x = 0; x < 10; x++) {
        for (y = 0; y < 10; y++) {
            map[x][y] = rand() % 2;
        }
    }
}

void printMap(int map[10][10]) {
    int x, y;
    for (y = 0; y < 10; y++) {
        for (x = 0; x < 10; x++) {
            if (map[x][y] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int movePlayer(int map[10][10], int x, int y, char direction) {
    switch (direction) {
        case 'w':
            if (y > 0 && map[x][y - 1] == 0) {
                return y - 1;
            }
            break;
        case 'a':
            if (x > 0 && map[x - 1][y] == 0) {
                return x - 1;
            }
            break;
        case's':
            if (y < 9 && map[x][y + 1] == 0) {
                return y + 1;
            }
            break;
        case 'd':
            if (x < 9 && map[x + 1][y] == 0) {
                return x + 1;
            }
            break;
    }
    return -1;
}

int checkWin(int map[10][10]) {
    int x, y;
    for (y = 0; y < 10; y++) {
        for (x = 0; x < 10; x++) {
            if (map[x][y] == 1) {
                return 0;
            }
        }
    }
    return 1;
}