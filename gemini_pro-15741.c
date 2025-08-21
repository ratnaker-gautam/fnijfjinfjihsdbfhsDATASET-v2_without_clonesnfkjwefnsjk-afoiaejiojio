//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    int alive;
} Invader;

Invader invaders[WIDTH * HEIGHT];

int playerX, playerY;
int playerLives;

int score;

void initGame() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        invaders[i].x = rand() % WIDTH;
        invaders[i].y = rand() % HEIGHT;
        invaders[i].alive = 1;
    }

    playerX = WIDTH / 2;
    playerY = HEIGHT - 1;
    playerLives = 3;

    score = 0;
}

void drawGame() {
    system("clear");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (invaders[y * WIDTH + x].alive) {
                printf("■");
            } else if (x == playerX && y == playerY) {
                printf("♥");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("Score: %d\n", score);
    printf("Lives: %d\n", playerLives);
}

void moveInvaders() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (invaders[i].alive) {
            invaders[i].x++;
            if (invaders[i].x == WIDTH) {
                invaders[i].x = 0;
                invaders[i].y++;
            }
        }
    }
}

void movePlayer(int dx) {
    playerX += dx;
    if (playerX < 0) {
        playerX = 0;
    } else if (playerX >= WIDTH) {
        playerX = WIDTH - 1;
    }
}

void fireBullet() {
    for (int y = playerY - 1; y >= 0; y--) {
        if (!invaders[y * WIDTH + playerX].alive) {
            invaders[y * WIDTH + playerX].alive = 1;
            score++;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    initGame();

    while (1) {
        drawGame();

        char c = getchar();
        switch (c) {
            case 'a':
                movePlayer(-1);
                break;
            case 'd':
                movePlayer(1);
                break;
            case ' ':
                fireBullet();
                break;
            case 'q':
                return 0;
        }

        moveInvaders();

        // Check if any invaders have reached the bottom of the screen
        for (int i = 0; i < WIDTH * HEIGHT; i++) {
            if (invaders[i].alive && invaders[i].y == HEIGHT - 1) {
                playerLives--;
                if (playerLives == 0) {
                    printf("Game over!\n");
                    return 0;
                }
            }
        }
    }

    return 0;
}