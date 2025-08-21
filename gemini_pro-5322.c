//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define W 80
#define H 24

int map[H][W];
int player_x, player_y;
int score;

void generate_map() {
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (rand() % 100 < 20) {
                map[y][x] = 1;
            } else {
                map[y][x] = 0;
            }
        }
    }
}

void print_map() {
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (x == player_x && y == player_y) {
                printf("@");
            } else if (map[y][x] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    player_x += dx;
    player_y += dy;
    if (player_x < 0) {
        player_x = 0;
    } else if (player_x >= W) {
        player_x = W - 1;
    }
    if (player_y < 0) {
        player_y = 0;
    } else if (player_y >= H) {
        player_y = H - 1;
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    player_x = W / 2;
    player_y = H / 2;
    score = 0;
    while (1) {
        print_map();
        printf("Score: %d\n", score);
        char c = getchar();
        switch (c) {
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
    }
    return 0;
}