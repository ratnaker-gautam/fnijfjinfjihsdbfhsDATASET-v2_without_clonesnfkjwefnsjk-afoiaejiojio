//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[HEIGHT][WIDTH];
int player_x, player_y;
int score;

void init_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                map[y][x] = 1; // Wall
            } else {
                map[y][x] = 0; // Floor
            }
        }
    }
}

void place_player() {
    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player_x && y == player_y) {
                printf("@"); // Player
            } else if (map[y][x] == 1) {
                printf("#"); // Wall
            } else {
                printf("."); // Floor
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

void main_loop() {
    while (1) {
        draw_map();

        int ch = getchar();
        switch (ch) {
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
        }
    }
}

int main() {
    init_map();
    place_player();
    main_loop();

    return 0;
}