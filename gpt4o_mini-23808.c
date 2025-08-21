//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5
#define BULLET_LIMIT 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Enemy;

typedef struct {
    Position pos;
    int alive;
} Bullet;

Enemy enemies[NUM_ENEMIES];
Bullet bullets[BULLET_LIMIT];
Position player;
int score = 0;

void initialize() {
    // Initialize player
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    // Initialize enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].pos.x = i * 7 + 2; // Some spacing
        enemies[i].pos.y = 1; // Start on top row
        enemies[i].alive = 1;
    }

    // Initialize bullets
    for (int i = 0; i < BULLET_LIMIT; i++) {
        bullets[i].alive = 0;
    }
}

int kbhit() {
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

void draw() {
    // Clear screen
    printf("\033[H\033[J");

    // Draw player
    for (int i = 0; i < WIDTH; i++) putchar('-');
    putchar('\n');

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                putchar('P');
            } else {
                int found = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (enemies[i].alive && enemies[i].pos.x == x && enemies[i].pos.y == y) {
                        putchar('E');
                        found = 1;
                        break;
                    }
                }
                for (int i = 0; i < BULLET_LIMIT; i++) {
                    if (bullets[i].alive && bullets[i].pos.x == x && bullets[i].pos.y == y) {
                        putchar('|');
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    putchar(' ');
                }
            }
        }
        putchar('\n');
    }

    for (int i = 0; i < WIDTH; i++) putchar('-');
    printf("\nScore: %d\n", score);
    fflush(stdout);
}

void update_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive) {
            // Move enemies down for simplicity
            enemies[i].pos.y++;
            if (enemies[i].pos.y >= HEIGHT) {
                enemies[i].alive = 0; // Mark enemy as not alive if it goes out
            }
        }
    }
}

void shoot() {
    for (int i = 0; i < BULLET_LIMIT; i++) {
        if (!bullets[i].alive) {
            bullets[i].pos.x = player.x;
            bullets[i].pos.y = player.y - 1;
            bullets[i].alive = 1;
            break;
        }
    }
}

void update_bullets() {
    for (int i = 0; i < BULLET_LIMIT; i++) {
        if (bullets[i].alive) {
            bullets[i].pos.y--;
            // Check for collision with enemies
            for (int j = 0; j < NUM_ENEMIES; j++) {
                if (enemies[j].alive && enemies[j].pos.x == bullets[i].pos.x && enemies[j].pos.y == bullets[i].pos.y) {
                    enemies[j].alive = 0;
                    bullets[i].alive = 0; // Bullet is consumed on successful hit
                    score += 10;
                    break;
                }
            }
            if (bullets[i].pos.y < 0) {
                bullets[i].alive = 0; // Remove bullet if it goes off screen
            }
        }
    }
}

int main() {
    initialize();

    while (1) {
        draw();
        update_enemies();
        update_bullets();

        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && player.x > 0) player.x--;
            else if (c == 'd' && player.x < WIDTH - 1) player.x++;
            else if (c == ' ') shoot();
            else if (c == 'q') break; // Quit on 'q' key
        }

        usleep(100000); // Delay for smoother gameplay
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}