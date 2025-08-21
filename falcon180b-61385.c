//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 80

char map[ROWS][COLS];
int player_x, player_y;
int end_x, end_y;

void generate_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    end_x = rand() % COLS;
    end_y = rand() % ROWS;
    map[end_x][end_y] = 'E';
    player_x = 0;
    player_y = 0;
}

void draw_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;
    if (new_x >= 0 && new_x < COLS && new_y >= 0 && new_y < ROWS && map[new_y][new_x]!= '#') {
        player_x = new_x;
        player_y = new_y;
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    generate_map();
    while (1) {
        draw_map();
        if (player_x == end_x && player_y == end_y) {
            printf("You win!\n");
            break;
        }
        char key;
        scanf("%c", &key);
        if (key == 'w' && move_player(0, -1)) {
            draw_map();
        } else if (key =='s' && move_player(0, 1)) {
            draw_map();
        } else if (key == 'a' && move_player(-1, 0)) {
            draw_map();
        } else if (key == 'd' && move_player(1, 0)) {
            draw_map();
        }
    }
    return 0;
}