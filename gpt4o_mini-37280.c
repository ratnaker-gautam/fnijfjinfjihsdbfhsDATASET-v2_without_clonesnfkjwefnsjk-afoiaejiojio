//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: shocked
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define INVADERS 10
#define BULLETS 3

typedef struct {
    int x;
    int y;
} Invader;

typedef struct {
    int x;
    int y;
    int active;
} Bullet;

Invader invaders[INVADERS];
Bullet bullets[BULLETS];
int playerX = WIDTH / 2;
int score = 0;
int gameOver = 0;

void setup() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100);
    srand(time(NULL));

    // Initialize invaders
    for (int i = 0; i < INVADERS; i++) {
        invaders[i].x = i * 3 + 1;
        invaders[i].y = 1;
    }

    // Initialize bullets
    for (int i = 0; i < BULLETS; i++) {
        bullets[i].active = 0;
    }
}

void draw() {
    clear();

    // Draw invaders
    for (int i = 0; i < INVADERS; i++) {
        if (invaders[i].y > 0) {
            mvprintw(invaders[i].y, invaders[i].x, "X");
        }
    }

    // Draw player
    mvprintw(HEIGHT - 1, playerX, "A");

    // Draw bullets
    for (int i = 0; i < BULLETS; i++) {
        if (bullets[i].active) {
            mvprintw(bullets[i].y, bullets[i].x, "|");
        }
    }

    mvprintw(0, 0, "Score: %d", score);
    if (gameOver) {
        mvprintw(HEIGHT / 2, WIDTH / 4, "GAME OVER");
        mvprintw(HEIGHT / 2 + 1, WIDTH / 4, "Your Score: %d", score);
    }
    
    refresh();
}

void input() {
    int ch = getch();
    if (ch == 'q') {
        gameOver = 1;
    } else if (ch == KEY_LEFT && playerX > 0) {
        playerX--;
    } else if (ch == KEY_RIGHT && playerX < WIDTH - 1) {
        playerX++;
    } else if (ch == ' ' && !gameOver) {
        for (int i = 0; i < BULLETS; i++) {
            if (!bullets[i].active) {
                bullets[i].x = playerX;
                bullets[i].y = HEIGHT - 2;
                bullets[i].active = 1;
                break;
            }
        }
    }
}

void update() {
    // Move invaders down
    for (int i = 0; i < INVADERS; i++) {
        if (invaders[i].y < HEIGHT - 1) {
            invaders[i].y++;
        } else {
            gameOver = 1;
        }
    }

    // Move bullets
    for (int i = 0; i < BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].y--;
            if (bullets[i].y < 1) {
                bullets[i].active = 0;
            }
        }
    }

    // Check for collisions
    for (int i = 0; i < BULLETS; i++) {
        if (bullets[i].active) {
            for (int j = 0; j < INVADERS; j++) {
                if (invaders[j].y == bullets[i].y && invaders[j].x == bullets[i].x) {
                    bullets[i].active = 0;
                    invaders[j].y = -1; // Mark as hit
                    score++;
                }
            }
        }
    }

    // Check if any invader has reached the last row
    for (int i = 0; i < INVADERS; i++) {
        if (invaders[i].y >= HEIGHT - 1) {
            gameOver = 1;
        }
    }
}

int main() {
    setup();

    while (!gameOver) {
        draw();
        input();
        update();
    }

    endwin();
    return 0;
}