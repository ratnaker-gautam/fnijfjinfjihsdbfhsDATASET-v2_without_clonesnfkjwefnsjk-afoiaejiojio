//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[WIDTH][HEIGHT];

struct player {
    int x, y;
    int hp;
};

struct enemy {
    int x, y;
    int hp;
};

void generate_map() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            map[i][j] = rand() % 10;
        }
    }
}

void print_map() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_player(struct player *player, int dx, int dy) {
    player->x += dx;
    player->y += dy;
}

void move_enemy(struct enemy *enemy, int dx, int dy) {
    enemy->x += dx;
    enemy->y += dy;
}

int main() {
    srand(time(NULL));

    struct player player;
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.hp = 100;

    struct enemy enemy;
    enemy.x = rand() % WIDTH;
    enemy.y = rand() % HEIGHT;
    enemy.hp = 100;

    generate_map();

    while (player.hp > 0 && enemy.hp > 0) {
        print_map();

        char input;
        scanf(" %c", &input);

        switch (input) {
            case 'w':
                move_player(&player, 0, -1);
                break;
            case 'a':
                move_player(&player, -1, 0);
                break;
            case 's':
                move_player(&player, 0, 1);
                break;
            case 'd':
                move_player(&player, 1, 0);
                break;
        }

        move_enemy(&enemy, player.x - enemy.x, player.y - enemy.y);

        if (player.x == enemy.x && player.y == enemy.y) {
            player.hp -= 10;
            enemy.hp -= 10;
        }
    }

    if (player.hp <= 0) {
        printf("You lose!\n");
    } else {
        printf("You win!\n");
    }

    return 0;
}