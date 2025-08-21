//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    WALL,
    EMPTY,
    PLAYER,
    ENEMY
};

int map[10][10];
int player_x, player_y;
int enemy_x, enemy_y;

void init() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            map[i][j] = WALL;
        }
    }
    player_x = 0;
    player_y = 0;
    enemy_x = rand() % 10;
    enemy_y = rand() % 10;
    map[enemy_x][enemy_y] = ENEMY;
}

void print_map() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            switch (map[i][j]) {
                case WALL:
                    printf("#");
                    break;
                case EMPTY:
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

int main() {
    init();
    while (1) {
        print_map();
        int input = getchar();
        switch (input) {
            case 'w':
                if (player_y > 0 && map[player_x][player_y - 1] == EMPTY) {
                    player_y--;
                }
                break;
            case's':
                if (player_y < 9 && map[player_x][player_y + 1] == EMPTY) {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && map[player_x - 1][player_y] == EMPTY) {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < 9 && map[player_x + 1][player_y] == EMPTY) {
                    player_x++;
                }
                break;
            case 'q':
                exit(0);
            default:
                break;
        }
        if (player_x == enemy_x && player_y == enemy_y) {
            printf("You lost!\n");
            exit(0);
        }
    }
    return 0;
}