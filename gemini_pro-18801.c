//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    char symbol;
} Entity;

typedef struct {
    Entity player;
    Entity enemies[10];
    char map[HEIGHT][WIDTH];
} GameState;

void generate_map(GameState *state) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            state->map[y][x] = (rand() % 100 < 20) ? '#' : '.';
        }
    }
}

void generate_entities(GameState *state) {
    state->player.x = rand() % WIDTH;
    state->player.y = rand() % HEIGHT;
    state->player.symbol = '@';

    for (int i = 0; i < 10; i++) {
        state->enemies[i].x = rand() % WIDTH;
        state->enemies[i].y = rand() % HEIGHT;
        state->enemies[i].symbol = 'E';
    }
}

void print_map(GameState *state) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (state->player.x == x && state->player.y == y) {
                printf("@");
            } else {
                printf("%c", state->map[y][x]);
            }
        }
        printf("\n");
    }
}

void update(GameState *state) {
    // TODO: Implement movement and combat
}

int main() {
    srand(time(NULL));

    GameState state;
    generate_map(&state);
    generate_entities(&state);

    while (1) {
        print_map(&state);
        update(&state);
    }

    return 0;
}