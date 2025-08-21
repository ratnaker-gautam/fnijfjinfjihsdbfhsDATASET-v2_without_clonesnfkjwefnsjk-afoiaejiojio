//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOM_SIZE 10
#define MAX_ROOMS 5
#define MAP_SIZE 20

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    char symbol;
} Entity;

typedef struct {
    char name[20];
    Entity player;
    Entity enemies[MAX_ROOMS];
    int enemy_count;
    char map[MAP_SIZE][MAP_SIZE];
} Game;

void initialize_game(Game *game) {
    strcpy(game->name, "Rogue-like Cave");
    game->player.position.x = MAP_SIZE / 2;
    game->player.position.y = MAP_SIZE / 2;
    game->player.symbol = '@';
    game->enemy_count = 0;
    memset(game->map, '.', sizeof(game->map));
    
    // Randomly place enemies
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (game->enemy_count < MAX_ROOMS) {
            int x = rand() % MAP_SIZE;
            int y = rand() % MAP_SIZE;
            game->enemies[game->enemy_count].position.x = x;
            game->enemies[game->enemy_count].position.y = y;
            game->enemies[game->enemy_count].symbol = 'E';
            game->map[y][x] = 'E';
            game->enemy_count++;
        }
    }
    game->map[game->player.position.y][game->player.position.x] = '@';
}

void draw_map(Game *game) {
    system("clear"); // Clears the terminal on Linux
    printf("%s\n", game->name);
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            putchar(game->map[i][j]);
        }
        putchar('\n');
    }
}

void move_player(Game *game, char direction) {
    int new_x = game->player.position.x;
    int new_y = game->player.position.y;
    
    switch (direction) {
        case 'w': new_y = (new_y > 0) ? new_y - 1 : new_y; break;
        case 's': new_y = (new_y < MAP_SIZE - 1) ? new_y + 1 : new_y; break;
        case 'a': new_x = (new_x > 0) ? new_x - 1 : new_x; break;
        case 'd': new_x = (new_x < MAP_SIZE - 1) ? new_x + 1 : new_x; break;
        default: break;
    }

    // Check for enemy collision.
    for (int i = 0; i < game->enemy_count; i++) {
        if (game->enemies[i].position.x == new_x && game->enemies[i].position.y == new_y) {
            printf("You encountered an enemy! Game Over.\n");
            exit(0);
        }
    }

    // Move player
    game->map[game->player.position.y][game->player.position.x] = '.';
    game->player.position.x = new_x;
    game->player.position.y = new_y;
    game->map[game->player.position.y][game->player.position.x] = game->player.symbol;
}

void play_game(Game *game) {
    char action;
    while (1) {
        draw_map(game);
        printf("Enter your next move (w/a/s/d): ");
        scanf(" %c", &action);
        move_player(game, action);
    }
}

int main() {
    Game game;
    initialize_game(&game);
    play_game(&game);
    return 0;
}