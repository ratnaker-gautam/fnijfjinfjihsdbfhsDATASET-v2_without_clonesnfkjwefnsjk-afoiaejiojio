//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 5
#define BULLET_COUNT 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Alien;

typedef struct {
    Position pos;
    int active;
} Bullet;

void setup();
void draw(Alien aliens[], Bullet bullets[], int playerPos);
int kbhit();
int getch();
void updateAliens(Alien aliens[], int *gameOver);
void updateBullets(Bullet bullets[], Alien aliens[], int *score);
void clearScreen();
void delay(int milliseconds);

int main() {
    setup();

    Alien aliens[ALIEN_COUNT];
    Bullet bullets[BULLET_COUNT];
    int playerPos = WIDTH / 2;
    int score = 0;
    int gameOver = 0;

    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].pos.x = i * (WIDTH / ALIEN_COUNT);
        aliens[i].pos.y = 1;
        aliens[i].alive = 1;
    }

    for (int i = 0; i < BULLET_COUNT; i++) {
        bullets[i].active = 0;
    }

    while (!gameOver) {
        clearScreen();
        draw(aliens, bullets, playerPos);
        printf("Score: %d\n", score);

        if (kbhit()) {
            int ch = getch();
            if (ch == 'a' && playerPos > 0) playerPos--;
            else if (ch == 'd' && playerPos < WIDTH - 1) playerPos++;
            else if (ch == ' ') {
                for (int i = 0; i < BULLET_COUNT; i++) {
                    if (!bullets[i].active) {
                        bullets[i].pos.x = playerPos;
                        bullets[i].pos.y = HEIGHT - 2;
                        bullets[i].active = 1;
                        break;
                    }
                }
            }
        }

        updateAliens(aliens, &gameOver);
        updateBullets(bullets, aliens, &score);
        delay(100);
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}

void setup() {
    system("clear");
    // Additional setup can go here if required.
}

void draw(Alien aliens[], Bullet bullets[], int playerPos) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x == playerPos) {
                printf("^"); // Player
            } else {
                int isAlien = 0;
                for (int i = 0; i < ALIEN_COUNT; i++) {
                    if (aliens[i].alive && aliens[i].pos.x == x && aliens[i].pos.y == y) {
                        printf("A"); // Alien
                        isAlien = 1;
                        break;
                    }
                }

                if (!isAlien) {
                    int isBullet = 0;
                    for (int i = 0; i < BULLET_COUNT; i++) {
                        if (bullets[i].active && bullets[i].pos.x == x && bullets[i].pos.y == y) {
                            printf("|"); // Bullet
                            isBullet = 1;
                            break;
                        }
                    }

                    if (!isBullet) {
                        printf(" "); // Empty Space
                    }
                }
            }
        }
        printf("\n");
    }
}

void updateAliens(Alien aliens[], int *gameOver) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive) {
            aliens[i].pos.y++;
            if (aliens[i].pos.y >= HEIGHT - 1) {
                *gameOver = 1; // Game over if an alien reaches the bottom
            }
        }
    }
}

void updateBullets(Bullet bullets[], Alien aliens[], int *score) {
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].active) {
            bullets[i].pos.y--;
            if (bullets[i].pos.y < 0) {
                bullets[i].active = 0; // Deactivate bullet if it goes off screen
            } else {
                for (int j = 0; j < ALIEN_COUNT; j++) {
                    if (aliens[j].alive && bullets[i].pos.x == aliens[j].pos.x && bullets[i].pos.y == aliens[j].pos.y) {
                        aliens[j].alive = 0; // Hit an alien
                        bullets[i].active = 0; // Deactivate bullet
                        (*score)++;
                    }
                }
            }
        }
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes for clearing the screen
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echoing
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int getch() {
    int ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echoing
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void delay(int milliseconds) {
    usleep(milliseconds * 1000); // Delay using microseconds
}