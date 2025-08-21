//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5

struct Player {
    int x;
    int score;
};

struct Enemy {
    int x;
    int y;
    int alive;
};

struct Bullet {
    int x;
    int y;
    int active;
};

struct Player player;
struct Enemy enemies[NUM_ENEMIES];
struct Bullet bullet;

void init_game() {
    player.x = WIDTH / 2;
    player.score = 0;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * 7 + 5;
        enemies[i].y = 1;
        enemies[i].alive = 1;
    }

    bullet.active = 0;
}

void draw_game() {
    system("clear");
    
    // Draw player
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player.x) {
                printf("^");
            } else if (bullet.active && bullet.y == i && bullet.x == j) {
                printf("|");
            } else {
                int enemy_found = 0;
                for (int k = 0; k < NUM_ENEMIES; k++) {
                    if (enemies[k].alive && enemies[k].x == j && enemies[k].y == i) {
                        printf("X");
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", player.score);
    printf("Use 'a' to move left, 'd' to move right, 'space' to shoot\n");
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

void update_bullet() {
    if (bullet.active) {
        bullet.y--;
        if (bullet.y < 0) {
            bullet.active = 0;
        }
    }
}

void check_collision() {
    if (bullet.active) {
        for (int i = 0; i < NUM_ENEMIES; i++) {
            if (enemies[i].alive && bullet.x == enemies[i].x && bullet.y == enemies[i].y) {
                enemies[i].alive = 0;
                bullet.active = 0;
                player.score += 10;
            }
        }
    }
}

void process_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player.x > 0) {
            player.x--;
        } else if (ch == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (ch == ' ' && !bullet.active) {
            bullet.x = player.x;
            bullet.y = HEIGHT - 2; // Just above the player
            bullet.active = 1;
        }
    }
}

void game_loop() {
    while (1) {
        process_input();
        update_bullet();
        check_collision();
        draw_game();
        usleep(100000); // Control game speed
    }
}

int main() {
    init_game();
    game_loop();
    return 0;
}