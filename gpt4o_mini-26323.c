//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_WIDTH 4
#define ROOM_HEIGHT 4

typedef struct {
    int x, y;
} Position;

typedef struct {
    char map[MAP_HEIGHT][MAP_WIDTH];
    Position player;
} Game;

void initialize_map(Game *game) {
    for(int i = 0; i < MAP_HEIGHT; i++) {
        for(int j = 0; j < MAP_WIDTH; j++) {
            game->map[i][j] = '#'; // wall
        }
    }
}

void create_room(Game *game, int startX, int startY) {
    for(int i = startY; i < startY + ROOM_HEIGHT; i++) {
        for(int j = startX; j < startX + ROOM_WIDTH; j++) {
            if (i >= 0 && i < MAP_HEIGHT && j >= 0 && j < MAP_WIDTH) {
                game->map[i][j] = '.'; // floor
            }
        }
    }
}

void generate_rooms(Game *game) {
    srand(time(NULL));
    for(int i = 0; i < NUM_ROOMS; i++) {
        int roomX = rand() % (MAP_WIDTH - ROOM_WIDTH - 1);
        int roomY = rand() % (MAP_HEIGHT - ROOM_HEIGHT - 1);
        create_room(game, roomX, roomY);
    }
}

void place_player(Game *game) {
    game->player.x = rand() % (MAP_WIDTH - 1);
    game->player.y = rand() % (MAP_HEIGHT - 1);
    if(game->map[game->player.y][game->player.x] != '.') {
        game->player.x = 1; // Start at the top left if blocked
        game->player.y = 1; // Start at the top left if blocked
    }
}

void print_map(Game *game) {
    system("clear"); // Clear the screen

    for(int i = 0; i < MAP_HEIGHT; i++) {
        for(int j = 0; j < MAP_WIDTH; j++) {
            if (i == game->player.y && j == game->player.x) {
                printf("@"); // Player symbol
            } else {
                printf("%c", game->map[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(Game *game, char direction) {
    int newX = game->player.x;
    int newY = game->player.y;

    switch(direction) {
        case 'w': newY--; break; // up
        case 's': newY++; break; // down
        case 'a': newX--; break; // left
        case 'd': newX++; break; // right
    }

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        if (game->map[newY][newX] == '.') {
            game->player.x = newX;
            game->player.y = newY;
        }
    }
}

int main() {
    Game game;
    initialize_map(&game);
    generate_rooms(&game);
    place_player(&game);

    char input;
    while(1) {
        print_map(&game);
        printf("Move (w/a/s/d to move, q to quit): ");
        input = getchar();
        getchar(); // To consume newline

        if(input == 'q') {
            break;
        }

        move_player(&game, input);
    }

    printf("Game Over!\n");
    return 0;
}