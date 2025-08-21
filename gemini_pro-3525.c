//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point pos;
    int hp;
    int max_hp;
    int atk;
    int def;
} player;

typedef struct {
    point pos;
    int hp;
    int atk;
    int def;
} enemy;

char map[MAP_HEIGHT][MAP_WIDTH];

player player1;
enemy enemies[10];
int num_enemies = 0;

void generate_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (rand() % 100 < 20) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }
}

void place_player() {
    player1.pos.x = rand() % MAP_WIDTH;
    player1.pos.y = rand() % MAP_HEIGHT;
    map[player1.pos.y][player1.pos.x] = '@';
}

void place_enemies() {
    for (int i = 0; i < num_enemies; i++) {
        enemies[i].pos.x = rand() % MAP_WIDTH;
        enemies[i].pos.y = rand() % MAP_HEIGHT;
        if (map[enemies[i].pos.y][enemies[i].pos.x] != '@') {
            map[enemies[i].pos.y][enemies[i].pos.x] = 'E';
        } else {
            i--;
        }
    }
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (map[player1.pos.y + dy][player1.pos.x + dx] != '#') {
        map[player1.pos.y][player1.pos.x] = '.';
        player1.pos.x += dx;
        player1.pos.y += dy;
        map[player1.pos.y][player1.pos.x] = '@';
    }
}

void combat(enemy *e) {
    int player_atk = player1.atk - e->def;
    int enemy_atk = e->atk - player1.def;
    while (player1.hp > 0 && e->hp > 0) {
        e->hp -= player_atk;
        player1.hp -= enemy_atk;
    }
    if (player1.hp <= 0) {
        printf("You died!\n");
        exit(0);
    } else {
        map[e->pos.y][e->pos.x] = '.';
        num_enemies--;
    }
}

void game_loop() {
    while (1) {
        print_map();
        char c = getchar();
        switch (c) {
            case 'w':
                move_player(0, -1);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                exit(0);
                break;
        }
        for (int i = 0; i < num_enemies; i++) {
            int dx = player1.pos.x - enemies[i].pos.x;
            int dy = player1.pos.y - enemies[i].pos.y;
            if (abs(dx) + abs(dy) <= 1) {
                combat(&enemies[i]);
            } else {
                if (abs(dx) > abs(dy)) {
                    if (dx > 0) {
                        if (map[enemies[i].pos.y][enemies[i].pos.x + 1] != '#') {
                            map[enemies[i].pos.y][enemies[i].pos.x] = '.';
                            enemies[i].pos.x++;
                            map[enemies[i].pos.y][enemies[i].pos.x] = 'E';
                        }
                    } else {
                        if (map[enemies[i].pos.y][enemies[i].pos.x - 1] != '#') {
                            map[enemies[i].pos.y][enemies[i].pos.x] = '.';
                            enemies[i].pos.x--;
                            map[enemies[i].pos.y][enemies[i].pos.x] = 'E';
                        }
                    }
                } else {
                    if (dy > 0) {
                        if (map[enemies[i].pos.y + 1][enemies[i].pos.x] != '#') {
                            map[enemies[i].pos.y][enemies[i].pos.x] = '.';
                            enemies[i].pos.y++;
                            map[enemies[i].pos.y][enemies[i].pos.x] = 'E';
                        }
                    } else {
                        if (map[enemies[i].pos.y - 1][enemies[i].pos.x] != '#') {
                            map[enemies[i].pos.y][enemies[i].pos.x] = '.';
                            enemies[i].pos.y--;
                            map[enemies[i].pos.y][enemies[i].pos.x] = 'E';
                        }
                    }
                }
            }
        }
        if (num_enemies == 0) {
            printf("You win!\n");
            exit(0);
        }
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    place_player();
    place_enemies();
    game_loop();
    return 0;
}