//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[WIDTH][HEIGHT];
int playerX = WIDTH / 2;
int playerY = HEIGHT / 2;
int score = 0;

void initMap() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            map[i][j] = 0;
        }
    }
}

void printMap() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerY && j == playerX) {
                printf("@");
            } else if (map[j][i] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    if (playerX + dx >= 0 && playerX + dx < WIDTH && playerY + dy >= 0 && playerY + dy < HEIGHT && map[playerX + dx][playerY + dy] != 1) {
        playerX += dx;
        playerY += dy;
    }
}

void generateFood() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    while (map[x][y] == 1) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    }
    map[x][y] = 1;
}

int main() {
    initMap();
    generateFood();
    printMap();

    while (1) {
        char input = getchar();

        switch (input) {
            case 'w':
                movePlayer(0, -1);
                break;
            case 's':
                movePlayer(0, 1);
                break;
            case 'a':
                movePlayer(-1, 0);
                break;
            case 'd':
                movePlayer(1, 0);
                break;
        }

        if (map[playerX][playerY] == 1) {
            score++;
            generateFood();
        }

        printMap();
        printf("Score: %d\n", score);
    }

    return 0;
}