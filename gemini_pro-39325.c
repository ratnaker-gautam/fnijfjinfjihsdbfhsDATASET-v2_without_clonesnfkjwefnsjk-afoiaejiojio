//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: inquisitive
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x, y;
    char c;
} Entity;

char map[HEIGHT][WIDTH];
Entity player;
int score;

void init_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = '.';
        }
    }
}

void place_entity(Entity *e, int x, int y) {
    e->x = x;
    e->y = y;
    map[y][x] = e->c;
}

void generate_map() {
    init_map();
    
    // Randomly place the player
    player.c = '@';
    place_entity(&player, rand() % WIDTH, rand() % HEIGHT);
    
    // Randomly place some walls
    for (int i = 0; i < 50; i++) {
        map[rand() % HEIGHT][rand() % WIDTH] = '#';
    }
}

void move_player(int dx, int dy) {
    if (map[player.y + dy][player.x + dx] != '#') {
        map[player.y][player.x] = '.';
        player.x += dx;
        player.y += dy;
        map[player.y][player.x] = '@';
    }
}

void update_score() {
    score += 10;
    printf("Score: %d\n", score);
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    
    init_map();
    generate_map();
    
    while (1) {
        draw_map();
        
        // Get the player's input
        char c = getchar();
        
        // Handle the input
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
}