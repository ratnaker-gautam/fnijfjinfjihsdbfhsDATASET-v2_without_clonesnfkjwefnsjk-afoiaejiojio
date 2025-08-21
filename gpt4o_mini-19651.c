//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <pthread.h>

#define WIDTH 30
#define HEIGHT 15
#define MAX_BULLETS 5
#define MAX_INVADERS 10

char screen[HEIGHT][WIDTH];
int playerPos = WIDTH / 2;
int invaders[MAX_INVADERS][2]; // x, y positions
int bullets[MAX_BULLETS][2]; // x, y positions
int bulletCount = 0;
int gameOver = 0;

void initializeGame() {
    // Initialize invaders
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i][0] = i * (WIDTH / MAX_INVADERS);
        invaders[i][1] = 0;
    }
}

void clearScreen() {
    // Clear the console
    printf("\033[H\033[J");
}

void drawScreen() {
    clearScreen();
    // Draw player
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == playerPos) {
                printf("^");
            } else {
                int invaderFound = 0;
                for (int k = 0; k < MAX_INVADERS; k++) {
                    if (invaders[k][0] == j && invaders[k][1] == i) {
                        printf("X");
                        invaderFound = 1;
                        break;
                    }
                }
                if (invaderFound) {
                    continue;
                }

                int bulletFound = 0;
                for (int k = 0; k < bulletCount; k++) {
                    if (bullets[k][0] == j && bullets[k][1] == i) {
                        printf("|");
                        bulletFound = 1;
                        break;
                    }
                }
                if (!bulletFound) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void *moveInvaders(void *arg) {
    while (!gameOver) {
        for (int i = 0; i < MAX_INVADERS; i++) {
            if (invaders[i][1] < HEIGHT - 1) {
                invaders[i][1]++;
            } else {
                gameOver = 1; // Invader reached the player base
            }
        }
        usleep(500000); // Move invaders every half a second
    }
    return NULL;
}

void shoot() {
    if (bulletCount < MAX_BULLETS) {
        bullets[bulletCount][0] = playerPos;
        bullets[bulletCount][1] = HEIGHT - 2; // Start one line above the player
        bulletCount++;
    }
}

void updateBullets() {
    for (int i = 0; i < bulletCount; i++) {
        bullets[i][1]--;
        if (bullets[i][1] < 0) {
            bullets[i][0] = -1; // Mark bullet as out of bounds
        }
    }
}

void checkCollisions() {
    for (int i = 0; i < bulletCount; i++) {
        if (bullets[i][0] == -1)
            continue;
        for (int j = 0; j < MAX_INVADERS; j++) {
            if (bullets[i][0] == invaders[j][0] && bullets[i][1] == invaders[j][1]) {
                // Collision detected
                bullets[i][0] = -1; // Remove bullet
                invaders[j][1] = HEIGHT; // Move invader out of bounds
            }
        }
    }
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int main() {
    initializeGame();
    pthread_t invaderThread;
    pthread_create(&invaderThread, NULL, moveInvaders, NULL);

    while (!gameOver) {
        drawScreen();
        if (getch() == ' ') { // If spacebar is pressed
            shoot();
        }
        updateBullets();
        checkCollisions();
        usleep(100000); // Refresh every 0.1 second
    }

    pthread_cancel(invaderThread);
    printf("Game Over!\n");
    return 0;
}