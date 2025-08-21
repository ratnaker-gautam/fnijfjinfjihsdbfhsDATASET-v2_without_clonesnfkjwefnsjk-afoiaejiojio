//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ALIENS 10

typedef struct {
    int x, y;
} Alien;

typedef struct {
    int x, y;
    int alive;
} Bullet;

void init();
void draw(int playerX, Bullet bullet, Alien aliens[], int alienCount);
void update(Bullet *bullet, Alien aliens[], int alienCount, int *score);
void moveAliens(Alien aliens[], int alienCount);
void resetBullet(Bullet *bullet);

int main() {
    int playerX = WIDTH / 2;
    int score = 0;
    int gameover = 0;

    Bullet bullet = {playerX, HEIGHT - 2, 0};
    Alien aliens[MAX_ALIENS];

    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = i * 4 + 2;
        aliens[i].y = 1;
    }

    init();
    
    while (!gameover) {
        draw(playerX, bullet, aliens, MAX_ALIENS);
        int ch = getch();

        switch (ch) {
            case 'a': 
                if (playerX > 0) playerX--;
                break;
            case 'd': 
                if (playerX < WIDTH - 1) playerX++;
                break;
            case ' ':
                if (!bullet.alive) {
                    bullet.x = playerX;
                    bullet.y = HEIGHT - 2;
                    bullet.alive = 1;
                }
                break;
            case 'q': 
                gameover = 1;
                break;
        }

        update(&bullet, aliens, MAX_ALIENS, &score);
        moveAliens(aliens, MAX_ALIENS);
        usleep(50000);
    }

    endwin();
    printf("Game Over! Your Score: %d\n", score);
    return 0;
}

void init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(FALSE);
    refresh();
}

void draw(int playerX, Bullet bullet, Alien aliens[], int alienCount) {
    clear();
    mvprintw(0, 0, "Score: %d", bullet.x);
    mvprintw(HEIGHT - 1, 0, "Press 'q' to quit");

    // Draw player
    mvprintw(HEIGHT - 1, playerX, ">");

    // Draw bullet
    if (bullet.alive) {
        mvprintw(bullet.y, bullet.x, "|");
    }

    // Draw aliens
    for (int i = 0; i < alienCount; i++) {
        if (aliens[i].y > 0) {
            mvprintw(aliens[i].y, aliens[i].x, "A");
        }
    }

    refresh();
}

void update(Bullet *bullet, Alien aliens[], int alienCount, int *score) {
    if (bullet->alive) {
        bullet->y--;
        if (bullet->y < 1) {
            resetBullet(bullet);
        } else {
            // Check for collisions with aliens
            for (int i = 0; i < alienCount; i++) {
                if (aliens[i].y > 0 && bullet->x == aliens[i].x && bullet->y == aliens[i].y) {
                    aliens[i].y = -1; // Remove alien
                    resetBullet(bullet);
                    (*score) += 10; // Increase score
                    break;
                }
            }
        }
    }
}

void moveAliens(Alien aliens[], int alienCount) {
    for (int i = 0; i < alienCount; i++) {
        if (aliens[i].y > 0) {
            aliens[i].y++;
        }
    }
}

void resetBullet(Bullet *bullet) {
    bullet->alive = 0;
    bullet->y = -1;
}