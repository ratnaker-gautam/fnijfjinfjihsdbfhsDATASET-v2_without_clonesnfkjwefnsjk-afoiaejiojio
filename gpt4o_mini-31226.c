//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_AMOUNT 5
#define BULLET_AMOUNT 5

char screen[HEIGHT][WIDTH];
int playerX;
int alienY[ALIEN_AMOUNT];
int alienX[ALIEN_AMOUNT];
int bulletY[BULLET_AMOUNT];
int bulletX[BULLET_AMOUNT];
int score;
int gameOver;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    playerX = WIDTH / 2;
    for (int i = 0; i < ALIEN_AMOUNT; i++) {
        alienX[i] = i * 7 + 1;
        alienY[i] = 1;
    }

    for (int i = 0; i < BULLET_AMOUNT; i++) {
        bulletY[i] = -1;
        bulletX[i] = -1;
    }

    score = 0;
    gameOver = 0;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    if (gameOver) {
        printf("GAME OVER! Press 'R' to restart\n");
    } else {
        printf("Use 'a' to move left, 'd' to move right, 'space' to shoot.\n");
    }
}

void placePlayer() {
    screen[HEIGHT - 1][playerX] = '^';
}

void placeAliens() {
    for (int i = 0; i < ALIEN_AMOUNT; i++) {
        if (alienY[i] < HEIGHT) {
            screen[alienY[i]][alienX[i]] = 'V';
        }
    }
}

void placeBullets() {
    for (int i = 0; i < BULLET_AMOUNT; i++) {
        if (bulletY[i] >= 0) {
            screen[bulletY[i]][bulletX[i]] = '|';
        }
    }
}

void updateBullets() {
    for (int i = 0; i < BULLET_AMOUNT; i++) {
        if (bulletY[i] >= 0) {
            if (--bulletY[i] < 0) {
                bulletY[i] = -1; // bullet disappears
            } else {
                for (int j = 0; j < ALIEN_AMOUNT; j++) {
                    if (bulletY[i] == alienY[j] && bulletX[i] == alienX[j]) {
                        bulletY[i] = -1; // bullet disappears
                        alienY[j] = HEIGHT; // alien is destroyed
                        score += 10; // increment score
                    }
                }
            }
        }
    }
}

void moveAliens() {
    for (int i = 0; i < ALIEN_AMOUNT; i++) {
        if (alienY[i] < HEIGHT) {
            if (++alienY[i] >= HEIGHT - 1) {
                gameOver = 1; // game over if aliens reach the bottom
            }
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int character;
    character = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(character != EOF) {
        ungetc(character, stdin);
        return 1;
    }
    return 0;
}

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && playerX > 0) {
            playerX--;
        } else if (c == 'd' && playerX < WIDTH - 1) {
            playerX++;
        } else if (c == ' ' && !gameOver) {
            for (int i = 0; i < BULLET_AMOUNT; i++) {
                if (bulletY[i] < 0) {
                    bulletY[i] = HEIGHT - 2; // start from player's position
                    bulletX[i] = playerX;
                    break;
                }
            }
        } else if (c == 'r') {
            init();
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    while (1) {
        if (!gameOver) {
            input();
            updateBullets();
            moveAliens();
        }
        draw();
        placePlayer();
        placeAliens();
        placeBullets();
        usleep(100000); // adjust the speed of the game
    }
    return 0;
}