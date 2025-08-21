//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ENEMIES 10
#define ENEMY_CHANCE 5

#define PLAYER_CHAR '@'
#define ENEMY_CHAR 'e'
#define WALL_CHAR '#'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int hp;
} Enemy;

typedef struct {
    Position pos;
    int hp;
    int score;
} Player;

char grid[HEIGHT][WIDTH];
Enemy enemies[MAX_ENEMIES];
int num_enemies;
Player player;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY_CHAR;
        }
    }
}

void init_player() {
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT / 2;
    player.hp = 100;
    player.score = 0;
}

void init_enemies() {
    num_enemies = 0;
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (rand() % 100 < ENEMY_CHANCE) {
            enemies[num_enemies].pos.x = rand() % WIDTH;
            enemies[num_enemies].pos.y = rand() % HEIGHT;
            enemies[num_enemies].hp = 10;
            num_enemies++;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (grid[player.pos.y + dy][player.pos.x + dx] != WALL_CHAR) {
        player.pos.x += dx;
        player.pos.y += dy;
    }
}

void move_enemies() {
    for (int i = 0; i < num_enemies; i++) {
        int dx = player.pos.x - enemies[i].pos.x;
        int dy = player.pos.y - enemies[i].pos.y;
        if (abs(dx) > abs(dy)) {
            if (dx > 0) {
                if (grid[enemies[i].pos.y][enemies[i].pos.x + 1] != WALL_CHAR) {
                    enemies[i].pos.x++;
                }
            } else {
                if (grid[enemies[i].pos.y][enemies[i].pos.x - 1] != WALL_CHAR) {
                    enemies[i].pos.x--;
                }
            }
        } else {
            if (dy > 0) {
                if (grid[enemies[i].pos.y + 1][enemies[i].pos.x] != WALL_CHAR) {
                    enemies[i].pos.y++;
                }
            } else {
                if (grid[enemies[i].pos.y - 1][enemies[i].pos.x] != WALL_CHAR) {
                    enemies[i].pos.y--;
                }
            }
        }
    }
}

void update_grid() {
    init_grid();
    grid[player.pos.y][player.pos.x] = PLAYER_CHAR;
    for (int i = 0; i < num_enemies; i++) {
        grid[enemies[i].pos.y][enemies[i].pos.x] = ENEMY_CHAR;
    }
}

int check_collisions() {
    for (int i = 0; i < num_enemies; i++) {
        if (player.pos.x == enemies[i].pos.x && player.pos.y == enemies[i].pos.y) {
            player.hp -= 10;
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    init_grid();
    init_player();
    init_enemies();

    while (player.hp > 0) {
        update_grid();
        draw_grid();

        int ch = getchar();
        switch (ch) {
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
        }

        move_enemies();

        if (check_collisions()) {
            printf("You died!\n");
            break;
        }
    }

    return 0;
}