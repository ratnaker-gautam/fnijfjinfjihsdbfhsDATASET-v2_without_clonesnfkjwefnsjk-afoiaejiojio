//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 30

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int active;
} Bullet;

Player player;
Enemy enemies[MAX_ENEMIES];
Bullet bullets[3];

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = (i % 10) * 4 + 2;
        enemies[i].y = (i / 10);
        enemies[i].alive = 1;
    }

    for (int i = 0; i < 3; i++) {
        bullets[i].active = 0;
    }
}

void draw() {
    system("clear");
    for (int h = 0; h < HEIGHT; h++) {
        for (int w = 0; w < WIDTH; w++) {
            int is_player = (h == player.y && w == player.x);
            int is_bullet = 0;
            for (int b = 0; b < 3; b++) {
                if (bullets[b].active && bullets[b].x == w && bullets[b].y == h) {
                    is_bullet = 1;
                    break;
                }
            }
            int is_enemy = 0;
            for (int e = 0; e < MAX_ENEMIES; e++) {
                if (enemies[e].alive && enemies[e].x == w && enemies[e].y == h) {
                    is_enemy = 1;
                    break;
                }
            }

            if (is_player) {
                printf("A");
            } else if (is_bullet) {
                printf("|");
            } else if (is_enemy) {
                printf("V");
            } else {
                printf(" ");
            }
        }
        printf("\n");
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

void update_bullets() {
    for (int b = 0; b < 3; b++) {
        if (bullets[b].active) {
            bullets[b].y--;
            if (bullets[b].y < 0) {
                bullets[b].active = 0;
            }
            for (int e = 0; e < MAX_ENEMIES; e++) {
                if (enemies[e].alive && enemies[e].x == bullets[b].x && enemies[e].y == bullets[b].y) {
                    bullets[b].active = 0;
                    enemies[e].alive = 0;
                }
            }
        }
    }
}

void process_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player.x > 0) {
            player.x--;
        }
        if (c == 'd' && player.x < WIDTH - 1) {
            player.x++;
        }
        if (c == ' ') {
            for (int b = 0; b < 3; b++) {
                if (!bullets[b].active) {
                    bullets[b].x = player.x;
                    bullets[b].y = player.y - 1;
                    bullets[b].active = 1;
                    break;
                }
            }
        }
    }
}

int main() {
    init_game();
    while (1) {
        draw();
        process_input();
        update_bullets();
        usleep(200000); // Adjust game speed
    }
    return 0;
}