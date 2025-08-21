//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_ENEMIES 10
#define MAX_BULLETS 5

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int active;
} Bullet;

typedef struct {
    int x, y;
} Player;

Player player;
Enemy enemies[MAX_ENEMIES];
Bullet bullets[MAX_BULLETS];
int num_enemies = 5;
int score = 0;
int game_over = 0;

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < num_enemies; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT / 3;
        enemies[i].alive = 1;
    }

    memset(bullets, 0, sizeof(bullets));
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A");
            } else {
                int enemy_found = 0;
                for (int k = 0; k < MAX_ENEMIES; k++) {
                    if (enemies[k].alive && enemies[k].x == j && enemies[k].y == i) {
                        printf("X");
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    int bullet_found = 0;
                    for (int k = 0; k < MAX_BULLETS; k++) {
                        if (bullets[k].active && bullets[k].x == j && bullets[k].y == i) {
                            printf("|");
                            bullet_found = 1;
                            break;
                        }
                    }
                    if (!bullet_found) {
                        printf(" ");
                    }
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int r;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    r = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return r > 0 ? ch : 0;
}

void shoot() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i].x = player.x;
            bullets[i].y = player.y - 1;
            bullets[i].active = 1;
            break;
        }
    }
}

void update_bullets() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].y -= 1;
            if (bullets[i].y < 0) {
                bullets[i].active = 0;
            } else {
                for (int j = 0; j < MAX_ENEMIES; j++) {
                    if (enemies[j].alive && bullets[i].x == enemies[j].x && bullets[i].y == enemies[j].y) {
                        enemies[j].alive = 0;
                        bullets[i].active = 0;
                        score += 10;
                        break;
                    }
                }
            }
        }
    }
}

void update_enemies() {
    for (int i = 0; i < num_enemies; i++) {
        if (enemies[i].alive) {
            if (enemies[i].y + 1 >= HEIGHT) {
                game_over = 1;
            } else {
                enemies[i].y += 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    setup();

    while (!game_over) {
        draw();
        
        char ch = kbhit();
        if (ch != 0) {
            if (ch == 'a' && player.x > 0) 
                player.x--;
            else if (ch == 'd' && player.x < WIDTH - 1)
                player.x++;
            else if (ch == ' ') 
                shoot();
        }

        update_bullets();
        update_enemies();
        usleep(100000);
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}