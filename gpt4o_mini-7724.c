//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5
#define BULLET_SPEED 1

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int active;
} Bullet;

void initEnemies(Enemy enemies[]) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * 7 + 1; // Spread them across the screen
        enemies[i].y = 1;
        enemies[i].alive = 1;
    }
}

void drawEnemies(Enemy enemies[]) {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive) {
            printf("\033[%d;%dH👾", enemies[i].y + 1, enemies[i].x); // Enemy character
        }
    }
}

void drawBullet(Bullet bullet) {
    if (bullet.active) {
        printf("\033[%d;%dH|", bullet.y + 1, bullet.x); // Bullet character
    }
}

void clearScreen() {
    printf("\033[2J"); // Clear screen command
    printf("\033[0;0H"); // Move cursor to top left
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void updateBullet(Bullet *bullet) {
    if (bullet->active) {
        bullet->y -= BULLET_SPEED;
        if (bullet->y < 0) {
            bullet->active = 0; // Deactivate if it goes off screen
        }
    }
}

void handleInput(Bullet *bullet) {
    if (kbhit()) {
        char ch = getchar();
        if (ch == ' ') { // Spacebar fires bullet
            if (!bullet->active) {
                bullet->active = 1;
                bullet->x = WIDTH / 2; // Start bullet in middle
                bullet->y = HEIGHT - 3; // Start bullet above player
            }
        }
    }
}

void checkCollision(Bullet *bullet, Enemy enemies[]) {
    if (bullet->active) {
        for (int i = 0; i < NUM_ENEMIES; i++) {
            if (enemies[i].alive && (bullet->x >= enemies[i].x && bullet->x <= enemies[i].x + 3) &&
                (bullet->y == enemies[i].y)) {
                enemies[i].alive = 0; // Enemy hit
                bullet->active = 0; // Deactivate bullet
            }
        }
    }
}

int main() {
    Enemy enemies[NUM_ENEMIES];
    Bullet playerBullet = { 0, 0, 0 };
    
    initEnemies(enemies);
    clearScreen();
    
    while (1) {
        clearScreen();
        drawEnemies(enemies);
        drawBullet(playerBullet);
        
        handleInput(&playerBullet);
        updateBullet(&playerBullet);
        checkCollision(&playerBullet, enemies);
        
        usleep(100000); // Sleep for 100 milliseconds
    }
    
    return 0;
}