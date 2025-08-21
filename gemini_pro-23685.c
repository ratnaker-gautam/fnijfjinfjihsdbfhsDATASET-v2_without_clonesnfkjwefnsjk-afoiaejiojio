//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    char symbol;
} entity;

void init_entity(entity *e, int x, int y, char symbol) {
    e->pos.x = x;
    e->pos.y = y;
    e->symbol = symbol;
}

void draw_entity(entity *e) {
    printf("%c", e->symbol);
}

void move_entity(entity *e, int dx, int dy) {
    e->pos.x += dx;
    e->pos.y += dy;
}

void draw_screen(entity *player, entity *enemies, int num_enemies) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (player->pos.x == x && player->pos.y == y) {
                printf("@");
            } else {
                int found = 0;
                for (int i = 0; i < num_enemies; i++) {
                    if (enemies[i].pos.x == x && enemies[i].pos.y == y) {
                        printf("E");
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    entity player;
    init_entity(&player, WIDTH / 2, HEIGHT / 2, '@');

    entity enemies[10];
    for (int i = 0; i < 10; i++) {
        init_entity(&enemies[i], rand() % WIDTH, rand() % HEIGHT, 'E');
    }

    while (1) {
        // Get user input
        char input = getchar();

        // Move player
        switch (input) {
            case 'w':
                move_entity(&player, 0, -1);
                break;
            case 'a':
                move_entity(&player, -1, 0);
                break;
            case 's':
                move_entity(&player, 0, 1);
                break;
            case 'd':
                move_entity(&player, 1, 0);
                break;
        }

        // Move enemies
        for (int i = 0; i < 10; i++) {
            int dx = rand() % 3 - 1;
            int dy = rand() % 3 - 1;
            move_entity(&enemies[i], dx, dy);
        }

        // Draw screen
        draw_screen(&player, enemies, 10);
    }

    return 0;
}