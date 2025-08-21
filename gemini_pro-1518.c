//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define NUM_ENEMIES 10

typedef struct {
    int x, y;
    int health;
    int attack;
    int defense;
} Entity;

typedef struct {
    char glyph;
    int color;
} Tile;

Tile map[WIDTH][HEIGHT];
Entity player;
Entity enemies[NUM_ENEMIES];

void generate_map() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            map[x][y].glyph = '.';
            map[x][y].color = 0;
        }
    }

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
        enemies[i].health = 10;
        enemies[i].attack = 2;
        enemies[i].defense = 1;
    }

    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.health = 10;
    player.attack = 2;
    player.defense = 1;
}

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[x][y].glyph);
        }
        printf("\n");
    }
}

void update_entities() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].health > 0) {
            // TODO: Make enemies move towards the player.
        }
    }

    if (player.health <= 0) {
        printf("You died!\n");
        exit(0);
    }
}

void handle_input() {
    char input = getchar();

    switch (input) {
        case 'w':
            player.y--;
            break;
        case 's':
            player.y++;
            break;
        case 'a':
            player.x--;
            break;
        case 'd':
            player.x++;
            break;
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    draw_map();

    while (1) {
        update_entities();
        handle_input();
        draw_map();
    }

    return 0;
}