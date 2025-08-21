//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

#define PLAYER_X 40
#define PLAYER_Y 12
#define PLAYER_SYMBOL '^'

#define ENEMY_COUNT 5
#define ENEMY_SYMBOL '!'

#define OBSTACLE_COUNT 10
#define OBSTACLE_SYMBOL '#'

char map[MAP_WIDTH][MAP_HEIGHT];
int player_x, player_y;
int enemy_x[ENEMY_COUNT], enemy_y[ENEMY_COUNT];
int obstacle_x[OBSTACLE_COUNT], obstacle_y[OBSTACLE_COUNT];

void generate_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j] = ' ';
        }
    }

    // Place player
    map[PLAYER_X][PLAYER_Y] = PLAYER_SYMBOL;

    // Place enemies
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemy_x[i] = rand() % MAP_WIDTH;
        enemy_y[i] = rand() % MAP_HEIGHT;
        map[enemy_x[i]][enemy_y[i]] = ENEMY_SYMBOL;
    }

    // Place obstacles
    for (int i = 0; i < OBSTACLE_COUNT; i++) {
        obstacle_x[i] = rand() % MAP_WIDTH;
        obstacle_y[i] = rand() % MAP_HEIGHT;
        map[obstacle_x[i]][obstacle_y[i]] = OBSTACLE_SYMBOL;
    }
}

void print_map() {
    for (int i = 0; i < MAP_WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");

    for (int i = 0; i < MAP_HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[j][i]);
        }
        printf("#\n");
    }

    for (int i = 0; i < MAP_WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
}

void move_player(int dx, int dy) {
    if (map[player_x + dx][player_y + dy] != OBSTACLE_SYMBOL) {
        map[player_x][player_y] = ' ';
        player_x += dx;
        player_y += dy;
        map[player_x][player_y] = PLAYER_SYMBOL;
    }
}

void move_enemies() {
    for (int i = 0; i < ENEMY_COUNT; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        if (map[enemy_x[i] + dx][enemy_y[i] + dy] != OBSTACLE_SYMBOL) {
            map[enemy_x[i]][enemy_y[i]] = ' ';
            enemy_x[i] += dx;
            enemy_y[i] += dy;
            map[enemy_x[i]][enemy_y[i]] = ENEMY_SYMBOL;
        }
    }
}

int main() {
    srand(time(NULL));

    generate_map();

    while (1) {
        print_map();

        char input = getchar();

        switch (input) {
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

        move_enemies();
    }

    return 0;
}