//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    char icon;
} Entity;

Entity player;
Entity enemies[10];
int score = 0;

void init_game() {
    srand(time(NULL));
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.icon = '@';
    for (int i = 0; i < 10; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
        enemies[i].icon = 'X';
    }
}

void draw_game() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("%c", player.icon);
            } else {
                int found_enemy = 0;
                for (int i = 0; i < 10; i++) {
                    if (x == enemies[i].x && y == enemies[i].y) {
                        printf("%c", enemies[i].icon);
                        found_enemy = 1;
                        break;
                    }
                }
                if (!found_enemy) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void update_game() {
    char input = getchar();
    switch (input) {
        case 'w':
            player.y--;
            break;
        case 's':
            player.y++;
            break;
        case 'a':
            player.x--;
            break;
        case 'd':
            player.x++;
            break;
    }
    if (player.x < 0) player.x = 0;
    if (player.x >= WIDTH) player.x = WIDTH - 1;
    if (player.y < 0) player.y = 0;
    if (player.y >= HEIGHT) player.y = HEIGHT - 1;
    for (int i = 0; i < 10; i++) {
        int dx = player.x - enemies[i].x;
        int dy = player.y - enemies[i].y;
        if (dx * dx + dy * dy < 100) {
            score += 10;
            enemies[i].x = rand() % WIDTH;
            enemies[i].y = rand() % HEIGHT;
        }
    }
}

int main() {
    init_game();
    while (1) {
        draw_game();
        update_game();
    }
    return 0;
}