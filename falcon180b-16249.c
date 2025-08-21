//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

char map[ROWS][COLS];
int player_x = 0, player_y = 0;

void generate_map() {
    int x, y;
    for (y = 0; y < ROWS; y++) {
        for (x = 0; x < COLS; x++) {
            map[y][x] = rand() % 2? '.' : '#';
        }
    }
}

void draw_map() {
    int x, y;
    for (y = 0; y < ROWS; y++) {
        for (x = 0; x < COLS; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx, new_y = player_y + dy;
    if (new_x >= 0 && new_x < COLS && new_y >= 0 && new_y < ROWS && map[new_y][new_x]!= '#') {
        player_x = new_x;
        player_y = new_y;
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    draw_map();

    while (1) {
        char input;
        printf("Press a key to move: ");
        scanf("%c", &input);
        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case's':
                move_player(0, 1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 'd':
                move_player(1, 0);
                break;
            default:
                continue;
        }
        draw_map();
    }

    return 0;
}