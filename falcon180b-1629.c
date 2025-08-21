//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50
#define WALL '#'
#define PATH '.'
#define ENEMY 'E'
#define PLAYER '@'
#define TREASURE '$'

void generate_map(char map[ROWS][COLS]);
void print_map(char map[ROWS][COLS]);
int is_valid_move(int x, int y, char map[ROWS][COLS]);
void move_player(int *x, int *y, char map[ROWS][COLS]);
void fight_enemy(int x, int y, char map[ROWS][COLS]);

int main() {
    srand(time(NULL));
    char map[ROWS][COLS];
    generate_map(map);
    print_map(map);

    int player_x = 0;
    int player_y = 0;
    while (1) {
        char key = getchar();
        if (key == 'w' && is_valid_move(player_x, player_y - 1, map)) {
            player_y--;
        } else if (key =='s' && is_valid_move(player_x, player_y + 1, map)) {
            player_y++;
        } else if (key == 'a' && is_valid_move(player_x - 1, player_y, map)) {
            player_x--;
        } else if (key == 'd' && is_valid_move(player_x + 1, player_y, map)) {
            player_x++;
        }
        move_player(&player_x, &player_y, map);
        print_map(map);
        if (map[player_y][player_x] == ENEMY) {
            fight_enemy(player_x, player_y, map);
        }
    }
    return 0;
}

void generate_map(char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = WALL;
        }
    }
    map[0][0] = PATH;
    map[ROWS - 1][COLS - 1] = TREASURE;
    int num_enemies = rand() % 10 + 1;
    for (int i = 0; i < num_enemies; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        while (map[x][y]!= PATH) {
            x = rand() % ROWS;
            y = rand() % COLS;
        }
        map[x][y] = ENEMY;
    }
}

void print_map(char map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int x, int y, char map[ROWS][COLS]) {
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS) {
        return 0;
    }
    if (map[y][x] == WALL) {
        return 0;
    }
    return 1;
}

void move_player(int *x, int *y, char map[ROWS][COLS]) {
    if (is_valid_move(*x, *y - 1, map)) {
        (*y)--;
    } else if (is_valid_move(*x, *y + 1, map)) {
        (*y)++;
    } else if (is_valid_move(*x - 1, *y, map)) {
        (*x)--;
    } else if (is_valid_move(*x + 1, *y, map)) {
        (*x)++;
    }
}

void fight_enemy(int x, int y, char map[ROWS][COLS]) {
    if (map[y][x] == ENEMY) {
        map[y][x] = PATH;
        printf("You defeated the enemy!\n");
    } else {
        printf("There is no enemy here.\n");
    }
}