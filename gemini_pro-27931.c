//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[HEIGHT][WIDTH];
int player_x, player_y;

void generate_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 100 < 50) {
                map[y][x] = 1; // Wall
            } else {
                map[y][x] = 0; // Floor
            }
        }
    }
}

void display_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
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
    if (map[player_y + dy][player_x + dx] == 0) {
        player_x += dx;
        player_y += dy;
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;
    while (1) {
        display_map();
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
                return 0;
        }
    }
}