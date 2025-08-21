//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define MAP_SIZE 20

typedef struct {
    char map[HEIGHT][WIDTH];
    int player_x;
    int player_y;
    int num_monsters;
    int num_items;
    int num_doors;
} GameState;

void initialize_game(GameState* state) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            state->map[i][j] = '.';
        }
    }
    state->player_x = rand() % (WIDTH - 1);
    state->player_y = rand() % (HEIGHT - 1);
    state->num_monsters = rand() % (MAP_SIZE + 1);
    state->num_items = rand() % (MAP_SIZE + 1);
    state->num_doors = rand() % (MAP_SIZE + 1);
}

void print_map(GameState* state) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (state->map[i][j] == 'X') {
                printf("X");
            } else if (state->map[i][j] == 'P') {
                printf("P");
            } else if (state->map[i][j] == 'O') {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void print_player_info(GameState* state) {
    printf("Player X: %d, Y: %d\n", state->player_x, state->player_y);
}

int main() {
    GameState state;
    initialize_game(&state);
    print_map(&state);
    print_player_info(&state);

    return 0;
}