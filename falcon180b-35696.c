//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 80

typedef struct {
    int x;
    int y;
} Point;

Point player;
char map[ROWS][COLS];

void init_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    player.x = 0;
    player.y = 0;
    map[player.y][player.x] = '@';
}

void print_map() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_map();
    print_map();

    while (1) {
        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                if (player.y > 0 && map[player.y - 1][player.x] == '.') {
                    player.y--;
                    map[player.y][player.x] = '@';
                    map[player.y - 1][player.x] = '.';
                }
                break;
            case's':
                if (player.y < ROWS - 1 && map[player.y + 1][player.x] == '.') {
                    player.y++;
                    map[player.y][player.x] = '@';
                    map[player.y + 1][player.x] = '.';
                }
                break;
            case 'a':
                if (player.x > 0 && map[player.y][player.x - 1] == '.') {
                    player.x--;
                    map[player.y][player.x] = '@';
                    map[player.y][player.x - 1] = '.';
                }
                break;
            case 'd':
                if (player.x < COLS - 1 && map[player.y][player.x + 1] == '.') {
                    player.x++;
                    map[player.y][player.x] = '@';
                    map[player.y][player.x + 1] = '.';
                }
                break;
            default:
                break;
        }

        print_map();
    }

    return 0;
}