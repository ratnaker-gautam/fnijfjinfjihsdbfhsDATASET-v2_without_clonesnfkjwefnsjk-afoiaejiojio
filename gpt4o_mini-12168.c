//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_ROOMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Position player;
} Game;

void initialize_game(Game *game) {
    // Initialize grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game->grid[i][j] = '#'; // Wall
        }
    }

    // Place player
    game->player.x = 1;
    game->player.y = 1;
    game->grid[game->player.y][game->player.x] = '@'; // Player
}

void generate_rooms(Game *game) {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROOMS; i++) {
        int room_x = rand() % (WIDTH - 2) + 1; // random x, keep edge walls
        int room_y = rand() % (HEIGHT - 2) + 1; // random y, keep edge walls
        int room_width = rand() % 3 + 2; // room width
        int room_height = rand() % 3 + 2; // room height

        // Build room
        for (int y = room_y; y < room_y + room_height; y++) {
            for (int x = room_x; x < room_x + room_width; x++) {
                if (x < WIDTH - 1 && y < HEIGHT - 1) {
                    game->grid[y][x] = '.'; // Floor
                }
            }
        }
    }
}

void print_grid(Game *game) {
    system("clear"); // For Linux
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(game->grid[i][j]);
        }
        putchar('\n');
    }
}

void move_player(Game *game, int dx, int dy) {
    int new_x = game->player.x + dx;
    int new_y = game->player.y + dy;

    // Check for walls
    if (game->grid[new_y][new_x] != '#') {
        game->grid[game->player.y][game->player.x] = '.'; // Clear old position
        game->player.x = new_x;
        game->player.y = new_y;
        game->grid[game->player.y][game->player.x] = '@'; // Move player
    }
}

void game_loop(Game *game) {
    char command;

    while (1) {
        print_grid(game);
        printf("Move with WASD (w=up, s=down, a=left, d=right): ");
        scanf(" %c", &command);
        
        switch (command) {
            case 'w': move_player(game, 0, -1); break;
            case 's': move_player(game, 0, 1); break;
            case 'a': move_player(game, -1, 0); break;
            case 'd': move_player(game, 1, 0); break;
            case 'q': printf("Quitting the game. Goodbye!\n"); exit(0);
            default: printf("Invalid command!\n"); break;
        }
    }
}

int main() {
    Game game;
    initialize_game(&game);
    generate_rooms(&game);
    game_loop(&game);
    return 0;
}