//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define PLAYER 'P'
#define EMPTY '.'
#define WALL '#'
#define ENEMY 'E'
#define MAX_ENEMIES 3

typedef struct {
    int x, y;
} Position;

void initializeWorld(char world[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                world[i][j] = WALL;
            } else {
                world[i][j] = EMPTY;
            }
        }
    }
}

void placeEnemies(char world[HEIGHT][WIDTH]) {
    int count = 0;
    while (count < MAX_ENEMIES) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        if (world[y][x] == EMPTY) {
            world[y][x] = ENEMY;
            count++;
        }
    }
}

void displayWorld(char world[HEIGHT][WIDTH], Position playerPos) {
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerPos.y && j == playerPos.x) {
                printf("%c ", PLAYER);
            } else {
                printf("%c ", world[i][j]);
            }
        }
        printf("\n");
    }
}

int movePlayer(Position* playerPos, char world[HEIGHT][WIDTH], int dx, int dy) {
    int newX = playerPos->x + dx;
    int newY = playerPos->y + dy;

    if (world[newY][newX] != WALL) {
        playerPos->x = newX;
        playerPos->y = newY;
        return world[newY][newX] == ENEMY ? 1 : 0;
    }
    return 0;
}

void fight() {
    printf("You fought an enemy and won!\n");
}

int main() {
    srand(time(NULL));
    char world[HEIGHT][WIDTH];
    initializeWorld(world);
    placeEnemies(world);

    Position playerPos = {1, 1};  // Starting position for player
    int gameOver = 0;

    while (!gameOver) {
        displayWorld(world, playerPos);
        char move;
        printf("Move (WASD): ");
        scanf(" %c", &move);

        switch (move) {
            case 'w':
                gameOver = movePlayer(&playerPos, world, 0, -1);
                break;
            case 's':
                gameOver = movePlayer(&playerPos, world, 0, 1);
                break;
            case 'a':
                gameOver = movePlayer(&playerPos, world, -1, 0);
                break;
            case 'd':
                gameOver = movePlayer(&playerPos, world, 1, 0);
                break;
            default:
                printf("Invalid move! Use W (up), A (left), S (down), D (right).\n");
                break;
        }

        if (gameOver) {
            fight();
            printf("Game Over!\n");
        }
    }

    return 0;
}