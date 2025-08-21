//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef enum {
    WALL,
    FLOOR,
    PLAYER,
    ENEMY,
} Tile;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Tile type;
    Position position;
} Entity;

Entity player;
Entity enemy;

Tile map[HEIGHT][WIDTH];

void generate_level() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = WALL;
            } else {
                map[i][j] = rand() % 2 == 0 ? WALL : FLOOR;
            }
        }
    }

    player.position.x = 1 + rand() % (WIDTH - 2);
    player.position.y = 1 + rand() % (HEIGHT - 2);

    enemy.position.x = 1 + rand() % (WIDTH - 2);
    enemy.position.y = 1 + rand() % (HEIGHT - 2);

    while (player.position.x == enemy.position.x && player.position.y == enemy.position.y) {
        enemy.position.x = 1 + rand() % (WIDTH - 2);
        enemy.position.y = 1 + rand() % (HEIGHT - 2);
    }
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (map[i][j]) {
                case WALL:
                    printf("#");
                    break;
                case FLOOR:
                    printf(".");
                    break;
                case PLAYER:
                    printf("@");
                    break;
                case ENEMY:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (map[player.position.y + dy][player.position.x + dx] == FLOOR) {
        map[player.position.y][player.position.x] = FLOOR;
        player.position.x += dx;
        player.position.y += dy;
        map[player.position.y][player.position.x] = PLAYER;
    }
}

void move_enemy() {
    int dx = player.position.x - enemy.position.x;
    int dy = player.position.y - enemy.position.y;

    if (dx == 0 && dy == 0) {
        return;
    }

    if (abs(dx) > abs(dy)) {
        if (dx > 0) {
            if (map[enemy.position.y][enemy.position.x + 1] == FLOOR) {
                map[enemy.position.y][enemy.position.x] = FLOOR;
                enemy.position.x++;
                map[enemy.position.y][enemy.position.x] = ENEMY;
            }
        } else {
            if (map[enemy.position.y][enemy.position.x - 1] == FLOOR) {
                map[enemy.position.y][enemy.position.x] = FLOOR;
                enemy.position.x--;
                map[enemy.position.y][enemy.position.x] = ENEMY;
            }
        }
    } else {
        if (dy > 0) {
            if (map[enemy.position.y + 1][enemy.position.x] == FLOOR) {
                map[enemy.position.y][enemy.position.x] = FLOOR;
                enemy.position.y++;
                map[enemy.position.y][enemy.position.x] = ENEMY;
            }
        } else {
            if (map[enemy.position.y - 1][enemy.position.x] == FLOOR) {
                map[enemy.position.y][enemy.position.x] = FLOOR;
                enemy.position.y--;
                map[enemy.position.y][enemy.position.x] = ENEMY;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    generate_level();

    while (1) {
        print_map();

        char input = getchar();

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
                return 0;
        }

        move_enemy();
    }

    return 0;
}