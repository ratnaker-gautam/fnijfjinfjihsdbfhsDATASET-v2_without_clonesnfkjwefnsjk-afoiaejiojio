//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 25
#define HEIGHT 10
#define CHAR_EMPTY '.'
#define CHAR_WALL '#'
#define CHAR_PLAYER '@'
#define CHAR_ZOMBIE 'Z'
#define CHAR_ITEM '+'

typedef struct {
    int x, y;
} position;

position player, zombie[10], item;
char map[HEIGHT][WIDTH];

void generateMap() {
    int i, j, randomX, randomY;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j] = CHAR_EMPTY;
        }
    }

    for (i = 0; i < 5; i++) {
        do {
            randomX = rand() % (WIDTH - 1) + 1;
            randomY = rand() % (HEIGHT - 1) + 1;
        } while (map[randomY][randomX] != CHAR_EMPTY);

        map[randomY][randomX] = CHAR_ITEM;
        item.x = randomX;
        item.y = randomY;
    }

    for (i = 0; i < 10; i++) {
        do {
            randomX = rand() % (WIDTH - 1) + 1;
            randomY = rand() % (HEIGHT - 1) + 1;
        } while (randomX == player.x && randomY == player.y || map[randomY][randomX] == CHAR_WALL);

        zombie[i].x = randomX;
        zombie[i].y = randomY;
        map[zombie[i].y][zombie[i].x] = CHAR_ZOMBIE;
    }

    map[player.y][player.x] = CHAR_PLAYER;
}

void printMap() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (map[newY][newX] != CHAR_WALL) {
        player.x = newX;
        player.y = newY;
    }
}

void checkCollisionWithZombies() {
    int i;

    for (i = 0; i < 10; i++) {
        if (zombie[i].x == player.x && zombie[i].y == player.y) {
            printf("You got eaten by a zombie!\n");
            exit(0);
        }
    }
}

void main() {
    srand(time(NULL));
    generateMap();
    int dx, dy;

    while (1) {
        printMap();
        scanf("%d%d", &dx, &dy);
        movePlayer(dx, dy);
        checkCollisionWithZombies();
    }
}