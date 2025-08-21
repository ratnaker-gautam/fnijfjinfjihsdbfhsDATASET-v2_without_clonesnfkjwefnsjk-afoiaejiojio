//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Enemy;

void init_game(Player *player, Enemy enemies[], int *enemy_count) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;

    *enemy_count = 0;
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = i * 4 + 2;
        enemies[i].y = 1;
        enemies[i].alive = 1;
    }
}

void draw(Player player, Enemy enemies[], int enemy_count) {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("A");  // Player representation
            } else {
                int found = 0;
                for (int i = 0; i < enemy_count; i++) {
                    if (enemies[i].alive && enemies[i].x == x && enemies[i].y == y) {
                        printf("V");  // Enemy representation
                        found = 1;
                    }
                }
                if (!found) {
                    printf(" ");
                }
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update_enemies(Enemy enemies[], int enemy_count) {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT) {
                enemies[i].alive = 0; // Enemy goes out of bounds
            }
        }
    }
}

void process_input(Player *player) {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player->x > 0) {
            player->x--;
        } else if (c == 'd' && player->x < WIDTH - 1) {
            player->x++;
        }
    }
}

int main() {
    Player player;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;

    init_game(&player, enemies, &enemy_count);

    while (1) {
        draw(player, enemies, enemy_count);
        process_input(&player);
        update_enemies(enemies, enemy_count);
        usleep(300000);  // Delay for game speed
    }

    return 0;
}