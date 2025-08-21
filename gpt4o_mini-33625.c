//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_ROWS 5
#define ALIEN_COLS 10
#define BULLET_LIMIT 5

struct Player {
    int x, y;
};

struct Bullet {
    int x, y;
    int active;
};

struct Alien {
    int x, y;
    int active;
};

struct Bullet bullets[BULLET_LIMIT];
struct Alien aliens[ALIEN_ROWS][ALIEN_COLS];
struct Player player;
int score = 0;
int gameOver = 0;

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    for (int i = 0; i < BULLET_LIMIT; i++) {
        bullets[i].active = 0;
    }
    for (int r = 0; r < ALIEN_ROWS; r++) {
        for (int c = 0; c < ALIEN_COLS; c++) {
            aliens[r][c].x = c * 4 + 1; // Space between aliens
            aliens[r][c].y = r + 1; // 1 row space
            aliens[r][c].active = 1;
        }
    }
}

void draw() {
    system("clear");
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (r == player.y && c == player.x) {
                printf("A");
            } else {
                int isAlien = 0;
                for (int i = 0; i < ALIEN_ROWS; i++) {
                    for (int j = 0; j < ALIEN_COLS; j++) {
                        if (aliens[i][j].active && aliens[i][j].x == c && aliens[i][j].y == r) {
                            printf("V");
                            isAlien = 1;
                        }
                    }
                }
                if (!isAlien) {
                    int isBullet = 0;
                    for (int k = 0; k < BULLET_LIMIT; k++) {
                        if (bullets[k].active && bullets[k].x == c && bullets[k].y == r) {
                            printf("|");
                            isBullet = 1;
                        }
                    }
                    if (!isBullet) {
                        printf(" ");
                    }
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    if (gameOver) {
        printf("Game Over!\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player.x > 0) {
            player.x--;
        } else if (ch == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (ch == ' ') {
            for (int i = 0; i < BULLET_LIMIT; i++) {
                if (!bullets[i].active) {
                    bullets[i].x = player.x;
                    bullets[i].y = player.y - 1;
                    bullets[i].active = 1;
                    break;
                }
            }
        }
    }

    for (int i = 0; i < BULLET_LIMIT; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0;
            } else {
                for (int r = 0; r < ALIEN_ROWS; r++) {
                    for (int c = 0; c < ALIEN_COLS; c++) {
                        if (aliens[r][c].active && aliens[r][c].x == bullets[i].x && aliens[r][c].y == bullets[i].y) {
                            aliens[r][c].active = 0;
                            bullets[i].active = 0;
                            score += 10;
                        }
                    }
                }
            }
        }
    }

    int aliveAliens = 0;
    for (int r = 0; r < ALIEN_ROWS; r++) {
        for (int c = 0; c < ALIEN_COLS; c++) {
            if (aliens[r][c].active) {
                aliveAliens++;
                if (aliens[r][c].y >= HEIGHT - 1) {
                    gameOver = 1;
                }
            }
        }
    }

    if (aliveAliens <= 0) {
        printf("You Win!\n");
        gameOver = 1;
    }
}

int main() {
    init_game();
    while (!gameOver) {
        draw();
        update();
        usleep(100000); // Sleep for a short duration for game speed
    }
    return 0;
}