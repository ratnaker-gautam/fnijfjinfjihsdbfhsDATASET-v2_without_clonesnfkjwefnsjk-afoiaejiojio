//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surrealist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SEED 42

typedef struct {
    int x, y;
    char symbol;
} Entity;

Entity player = {WIDTH / 2, HEIGHT / 2, '@'};

void generate_map(char* map) {
    srand(SEED);
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        map[i] = rand() % 100 < 50 ? '.' : '#';
    }
}

void draw_map(char* map) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i * WIDTH + j]);
        }
        printf("\n");
    }
}

void update(char* map) {
    int dx = 0, dy = 0;
    switch (getchar()) {
        case 'w': dy = -1; break;
        case 's': dy = 1; break;
        case 'a': dx = -1; break;
        case 'd': dx = 1; break;
    }

    if (map[(player.y + dy) * WIDTH + player.x + dx] == '.') {
        player.y += dy;
        player.x += dx;
    }
}

int main() {
    char map[WIDTH * HEIGHT];
    generate_map(map);
    while (1) {
        draw_map(map);
        update(map);
    }
    return 0;
}