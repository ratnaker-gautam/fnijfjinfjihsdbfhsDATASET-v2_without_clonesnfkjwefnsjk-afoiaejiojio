//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

int map[WIDTH][HEIGHT];

typedef struct {
    int x, y;
} Player;

Player player;

void generate_map() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            map[i][j] = rand() % 2; // Generate a random map of 0s and 1s
        }
    }
}

void print_map() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", map[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    player.x += dx;
    player.y += dy;
    if (player.x < 0) player.x = 0;
    if (player.x >= WIDTH) player.x = WIDTH - 1;
    if (player.y < 0) player.y = 0;
    if (player.y >= HEIGHT) player.y = HEIGHT - 1;
}

int main() {
    srand(time(NULL));
    generate_map();
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    while (1) {
        print_map();
        char input = getchar();
        switch (input) {
            case 'h': move_player(-1, 0); break;
            case 'j': move_player(0, 1); break;
            case 'k': move_player(0, -1); break;
            case 'l': move_player(1, 0); break;
            case 'q': return 0;
        }
    }
    return 0;
}