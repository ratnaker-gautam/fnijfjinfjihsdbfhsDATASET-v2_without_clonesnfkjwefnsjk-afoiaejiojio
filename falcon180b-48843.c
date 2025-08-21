//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int playerX = rand() % 20;
    int playerY = rand() % 10;
    int treasureX = rand() % 20;
    int treasureY = rand() % 10;
    char map[20][10];
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    map[playerX][playerY] = '@';
    map[treasureX][treasureY] = '$';
    printf("Welcome to the Space Adventure!\n");
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
    int dx = 0;
    int dy = 0;
    while (1) {
        char key = getchar();
        switch (key) {
            case 'w':
                dy = -1;
                break;
            case's':
                dy = 1;
                break;
            case 'a':
                dx = -1;
                break;
            case 'd':
                dx = 1;
                break;
            default:
                break;
        }
        int newX = playerX + dx;
        int newY = playerY + dy;
        if (newX >= 0 && newX < 20 && newY >= 0 && newY < 10) {
            if (map[newX][newY] == '$') {
                printf("Congratulations! You found the treasure!\n");
                return 0;
            } else if (map[newX][newY] == '#') {
                printf("You hit a wall. Try another direction.\n");
            } else {
                playerX = newX;
                playerY = newY;
                map[playerX][playerY] = '@';
            }
        } else {
            printf("Invalid move. Try another direction.\n");
        }
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 10; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }
    }
    return 0;
}