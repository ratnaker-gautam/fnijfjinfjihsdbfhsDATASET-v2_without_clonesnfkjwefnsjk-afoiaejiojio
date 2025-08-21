//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ken Thompson
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_BULLETS 10
#define ALIEN_ROWS 5
#define ALIEN_COLS 10

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
    int active;
} Alien;

Alien aliens[ALIEN_ROWS][ALIEN_COLS];
Bullet bullets[MAX_BULLETS];
int playerX;
int score;

void initAliens() {
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            aliens[i][j].x = j * 2 + 1; // Little space between aliens
            aliens[i][j].y = i + 1;
            aliens[i][j].active = 1;
        }
    }
}

void initBullets() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        bullets[i].active = 0;
    }
}

void drawAliens() {
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            if (aliens[i][j].active) {
                mvprintw(aliens[i][j].y, aliens[i][j].x, "A");
            }
        }
    }
}

void drawBullets() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            mvprintw(bullets[i].y, bullets[i].x, "|");
        }
    }
}

void shootBullet() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i].x = playerX;
            bullets[i].y = LINES - 2; // Shoot from near the bottom
            bullets[i].active = 1;
            break;
        }
    }
}

void updateBullets() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets[i].active = 0; // Deactivate bullet if it goes off screen
            }
        }
    }
}

void checkBulletCollisions() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            for (int row = 0; row < ALIEN_ROWS; row++) {
                for (int col = 0; col < ALIEN_COLS; col++) {
                    if (aliens[row][col].active && bullets[i].x == aliens[row][col].x && bullets[i].y == aliens[row][col].y) {
                        aliens[row][col].active = 0; // Deactivate alien
                        bullets[i].active = 0; // Deactivate bullet
                        score += 10; // Increase score
                    }
                }
            }
        }
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100); // Loop every 100 milliseconds

    playerX = COLS / 2; // Start player in middle
    score = 0;

    initAliens();
    initBullets();

    while (1) {
        clear();
        mvprintw(0, 0, "Score: %d", score);
        mvprintw(LINES - 1, playerX, "^"); // Player representation
        drawAliens();
        drawBullets();
        refresh();

        int ch = getch();
        if (ch == KEY_LEFT && playerX > 0) playerX--;
        if (ch == KEY_RIGHT && playerX < COLS - 1) playerX++;
        if (ch == ' ') shootBullet();

        updateBullets();
        checkBulletCollisions();

        // Add game over condition
        for (int i = 0; i < ALIEN_ROWS; i++) {
            for (int j = 0; j < ALIEN_COLS; j++) {
                if (aliens[i][j].active && aliens[i][j].y >= LINES - 1) {
                    mvprintw(LINES / 2, COLS / 2 - 10, "GAME OVER!");
                    refresh();
                    sleep(2);
                    endwin(); // End ncurses mode
                    return 0;
                }
            }
        }
    }

    endwin(); // End ncurses mode
    return 0;
}