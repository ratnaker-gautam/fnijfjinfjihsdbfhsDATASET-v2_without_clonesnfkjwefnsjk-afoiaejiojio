//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    int speed;
    int score;
} Ship;

typedef struct {
    Ship ships[3];
    int num_ships;
} Fleet;

typedef struct {
    int x;
    int y;
    int size;
    int score;
} Alien;

typedef struct {
    Alien aliens[10];
    int num_aliens;
} Invasion;

typedef struct {
    bool is_game_over;
    bool is_pause;
} GameState;

void init_fleet(Fleet* fleet) {
    fleet->num_ships = 3;
    for (int i = 0; i < fleet->num_ships; i++) {
        fleet->ships[i].position.x = rand() % 800 + 50;
        fleet->ships[i].position.y = rand() % 600 + 50;
        fleet->ships[i].speed = 2;
    }
}

void init_invasion(Invasion* invasion) {
    invasion->num_aliens = 10;
    for (int i = 0; i < invasion->num_aliens; i++) {
        invasion->aliens[i].x = rand() % 800 + 50;
        invasion->aliens[i].y = rand() % 600 + 50;
        invasion->aliens[i].size = 1;
        invasion->aliens[i].score = 1;
    }
}

void update_fleet(Fleet* fleet) {
    for (int i = 0; i < fleet->num_ships; i++) {
        fleet->ships[i].position.y += fleet->ships[i].speed;
    }
}

void update_invasion(Invasion* invasion) {
    for (int i = 0; i < invasion->num_aliens; i++) {
        invasion->aliens[i].y += invasion->aliens[i].size;
    }
}

void draw_fleet(Fleet* fleet) {
    for (int i = 0; i < fleet->num_ships; i++) {
        printf("S %d %d\n", fleet->ships[i].position.x, fleet->ships[i].position.y);
    }
}

void draw_invasion(Invasion* invasion) {
    for (int i = 0; i < invasion->num_aliens; i++) {
        printf("A %d %d\n", invasion->aliens[i].x, invasion->aliens[i].y);
    }
}

void draw_game_over(GameState* game_state) {
    if (game_state->is_game_over) {
        printf("Game Over!\n");
    }
}

void draw_pause(GameState* game_state) {
    if (game_state->is_pause) {
        printf("Paused\n");
    }
}

void play_game(Fleet* fleet, Invasion* invasion, GameState* game_state) {
    while (!game_state->is_game_over) {
        update_fleet(fleet);
        update_invasion(invasion);
        draw_fleet(fleet);
        draw_invasion(invasion);
        draw_game_over(game_state);
        draw_pause(game_state);
        if (getchar() == 'p') {
            game_state->is_pause =!game_state->is_pause;
        }
    }
}

int main() {
    srand(time(0));
    Fleet fleet;
    Invasion invasion;
    GameState game_state;
    init_fleet(&fleet);
    init_invasion(&invasion);
    game_state.is_game_over = false;
    game_state.is_pause = false;
    play_game(&fleet, &invasion, &game_state);
    return 0;
}