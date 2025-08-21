//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define TREASURE 'T'
#define ENEMY 'E'
#define EMPTY ' '

typedef struct {
    int x;
    int y;
    int health;
    char *name;
} Character;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Character player;
} Game;

void initialize_game(Game *game) {
    memset(game->grid, EMPTY, sizeof(game->grid));
    game->player.x = rand() % HEIGHT;
    game->player.y = rand() % WIDTH;
    game->player.health = 100;
    game->player.name = "Romeo";
    game->grid[game->player.x][game->player.y] = game->player.name[0];

    // Populate the grid with treasures and enemies
    for (int i = 0; i < 5; i++) {
        int tx, ty;
        do {
            tx = rand() % HEIGHT;
            ty = rand() % WIDTH;
        } while (game->grid[tx][ty] != EMPTY);
        game->grid[tx][ty] = TREASURE;
    }

    for (int i = 0; i < 3; i++) {
        int ex, ey;
        do {
            ex = rand() % HEIGHT;
            ey = rand() % WIDTH;
        } while (game->grid[ex][ey] != EMPTY);
        game->grid[ex][ey] = ENEMY;
    }
}

void print_grid(Game *game) {
    printf("Health: %d\n", game->player.health);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(game->grid[i][j]);
            putchar(' ');
        }
        putchar('\n');
    }
}

void move_player(Game *game, int dx, int dy) {
    int new_x = game->player.x + dx;
    int new_y = game->player.y + dy;

    if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
        if (game->grid[new_x][new_y] == EMPTY) {
            game->grid[game->player.x][game->player.y] = EMPTY;
            game->player.x = new_x;
            game->player.y = new_y;
            game->grid[new_x][new_y] = game->player.name[0];
        } else if (game->grid[new_x][new_y] == TREASURE) {
            printf("A treasure glimmers at your feet!\n");
            game->grid[new_x][new_y] = game->player.name[0];
            game->player.x = new_x;
            game->player.y = new_y;
        } else if (game->grid[new_x][new_y] == ENEMY) {
            printf("An enemy approaches! You must defend your love!\n");
            game->player.health -= 20; // Lose health in combat
            if (game->player.health <= 0) {
                printf("Alas! Romeo has fallen in battle!\n");
                game->player.health = 0;
            } else {
                game->grid[new_x][new_y] = game->player.name[0];
                game->player.x = new_x;
                game->player.y = new_y;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Game game;
    initialize_game(&game);

    char command;
    while (game.player.health > 0) {
        print_grid(&game);
        printf("Move (w/a/s/d) or Quit (q): ");
        scanf(" %c", &command);
        
        switch (command) {
            case 'w': move_player(&game, -1, 0); break; // Up
            case 's': move_player(&game, 1, 0); break;  // Down
            case 'a': move_player(&game, 0, -1); break; // Left
            case 'd': move_player(&game, 0, 1); break;  // Right
            case 'q': 
                printf("Farewell! Until our next adventure!\n");
                exit(0);
            default: printf("Invalid command!\n");
        }
    }

    printf("The tale ends with a tragic silence.\n");
    return 0;
}