//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: synchronous
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    char symbol;
} Entity;

typedef struct {
    Entity player;
    Entity enemies[MAX_ENEMIES];
    int num_enemies;
} GameState;

void init_game(GameState *state) {
    state->player.x = WIDTH / 2;
    state->player.y = HEIGHT / 2;
    state->player.symbol = '@';

    state->num_enemies = 0;
}

void generate_enemies(GameState *state) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        state->enemies[i].x = rand() % WIDTH;
        state->enemies[i].y = rand() % HEIGHT;
        state->enemies[i].symbol = 'E';
    }

    state->num_enemies = MAX_ENEMIES;
}

void move_player(GameState *state, int dx, int dy) {
    state->player.x += dx;
    state->player.y += dy;

    if (state->player.x < 0) state->player.x = WIDTH - 1;
    else if (state->player.x >= WIDTH) state->player.x = 0;
    
    if (state->player.y < 0) state->player.y = HEIGHT - 1;
    else if (state->player.y >= HEIGHT) state->player.y = 0;
}

void move_enemies(GameState *state) {
    for (int i = 0; i < state->num_enemies; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        state->enemies[i].x += dx;
        state->enemies[i].y += dy;

        if (state->enemies[i].x < 0) state->enemies[i].x = WIDTH - 1;
        else if (state->enemies[i].x >= WIDTH) state->enemies[i].x = 0;
        
        if (state->enemies[i].y < 0) state->enemies[i].y = HEIGHT - 1;
        else if (state->enemies[i].y >= HEIGHT) state->enemies[i].y = 0;
    }
}

int has_collision(GameState *state) {
    for (int i = 0; i < state->num_enemies; i++) {
        if (state->player.x == state->enemies[i].x && state->player.y == state->enemies[i].y) {
            return 1;
        }
    }

    return 0;
}

void draw_game(GameState *state) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (state->player.x == x && state->player.y == y) {
                printf("@");
            } else {
                int found_enemy = 0;
                for (int i = 0; i < state->num_enemies; i++) {
                    if (state->enemies[i].x == x && state->enemies[i].y == y) {
                        printf("E");
                        found_enemy = 1;
                        break;
                    }
                }
                if (!found_enemy) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    GameState state;
    init_game(&state);
    generate_enemies(&state);

    while (!has_collision(&state)) {
        // Get player input
        char input = getchar();

        // Move player based on input
        switch (input) {
            case 'w':
                move_player(&state, 0, -1);
                break;
            case 's':
                move_player(&state, 0, 1);
                break;
            case 'a':
                move_player(&state, -1, 0);
                break;
            case 'd':
                move_player(&state, 1, 0);
                break;
            default:
                break;
        }

        // Move enemies
        move_enemies(&state);

        // Draw game
        draw_game(&state);
    }

    printf("Game over!\n");

    return 0;
}