//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x, y;
    char symbol;
} Entity;

Entity player = {WIDTH / 2, HEIGHT / 2, '@'};
Entity enemies[10];
int num_enemies = 0;

void generate_enemies() {
    for (int i = 0; i < 10; i++) {
        Entity enemy = {rand() % WIDTH, rand() % HEIGHT, 'E'};
        enemies[i] = enemy;
        num_enemies++;
    }
}

void update_player(char input) {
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
}

void update_enemies() {
    for (int i = 0; i < num_enemies; i++) {
        Entity enemy = enemies[i];
        int dx = player.x - enemy.x;
        int dy = player.y - enemy.y;
        if (dx != 0) {
            enemy.x += dx / abs(dx);
        }
        if (dy != 0) {
            enemy.y += dy / abs(dy);
        }
        enemies[i] = enemy;
    }
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char symbol = ' ';
            if (player.x == x && player.y == y) {
                symbol = player.symbol;
            }
            for (int i = 0; i < num_enemies; i++) {
                Entity enemy = enemies[i];
                if (enemy.x == x && enemy.y == y) {
                    symbol = enemy.symbol;
                }
            }
            printf("%c", symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_enemies();
    while (1) {
        char input = getchar();
        update_player(input);
        update_enemies();
        draw_map();
    }
    return 0;
}