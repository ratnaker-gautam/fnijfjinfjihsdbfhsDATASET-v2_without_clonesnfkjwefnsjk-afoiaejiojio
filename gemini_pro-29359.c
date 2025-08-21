//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 100
#define MAP_HEIGHT 50

#define PLAYER_START_X 50
#define PLAYER_START_Y 25

#define ENEMY_COUNT 10

typedef struct {
    int x;
    int y;
    int health;
    int attack;
    int defense;
} Entity;

Entity player;
Entity enemies[ENEMY_COUNT];

char map[MAP_WIDTH][MAP_HEIGHT];

void generate_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            if (i == 0 || i == MAP_WIDTH - 1 || j == 0 || j == MAP_HEIGHT - 1) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }
}

void place_player() {
    player.x = PLAYER_START_X;
    player.y = PLAYER_START_Y;
    player.health = 100;
    player.attack = 10;
    player.defense = 5;
}

void place_enemies() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].x = rand() % (MAP_WIDTH - 2) + 1;
        enemies[i].y = rand() % (MAP_HEIGHT - 2) + 1;
        enemies[i].health = 100;
        enemies[i].attack = 5;
        enemies[i].defense = 2;
    }
}

void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (player.x == j && player.y == i) {
                printf("@");
            } else if (map[j][i] == '#') {
                printf("#");
            } else {
                for (int k = 0; k < ENEMY_COUNT; k++) {
                    if (enemies[k].x == j && enemies[k].y == i) {
                        printf("E");
                        break;
                    }
                }
                if (map[j][i] == '.') {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (map[player.x + dx][player.y + dy] == '.' || map[player.x + dx][player.y + dy] == 'E') {
        player.x += dx;
        player.y += dy;
    }
}

void attack_enemy(int index) {
    enemies[index].health -= player.attack - enemies[index].defense;
    if (enemies[index].health <= 0) {
        map[enemies[index].x][enemies[index].y] = '.';
    }
}

void enemy_attack() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (abs(enemies[i].x - player.x) + abs(enemies[i].y - player.y) <= 1) {
            player.health -= enemies[i].attack - player.defense;
            if (player.health <= 0) {
                printf("You died!\n");
                exit(0);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    place_player();
    place_enemies();

    while (1) {
        draw_map();

        char input;
        printf("Enter a command (w, a, s, d, q): ");
        scanf(" %c", &input);

        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                exit(0);
                break;
        }

        for (int i = 0; i < ENEMY_COUNT; i++) {
            if (abs(enemies[i].x - player.x) + abs(enemies[i].y - player.y) <= 1) {
                attack_enemy(i);
            }
        }

        enemy_attack();
    }

    return 0;
}