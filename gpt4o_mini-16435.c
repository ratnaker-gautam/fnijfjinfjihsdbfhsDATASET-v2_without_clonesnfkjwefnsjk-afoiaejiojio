//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5

typedef enum { EMPTY, WALL, PLAYER, MONSTER } TileType;

typedef struct {
    TileType map[MAP_HEIGHT][MAP_WIDTH];
    int playerX;
    int playerY;
} GameState;

GameState game;

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (rand() % 10 < 2) {
                game.map[y][x] = WALL; // 20% chance for a wall
            } else {
                game.map[y][x] = EMPTY; 
            }
        }
    }
    game.playerX = 1;
    game.playerY = 1;
    game.map[game.playerY][game.playerX] = PLAYER;
}

void spawn_monsters() {
    int count = 0;
    while (count < NUM_MONSTERS) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;

        if (game.map[y][x] == EMPTY) {
            game.map[y][x] = MONSTER;
            count++;
        }
    }
}

void print_map() {
    system("clear"); // To clear the screen
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            switch (game.map[y][x]) {
                case EMPTY:   printf("."); break;
                case WALL:    printf("#"); break;
                case PLAYER:  printf("@"); break;
                case MONSTER: printf("M"); break;
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int newX = game.playerX + dx;
    int newY = game.playerY + dy;
    if (newX < 0 || newX >= MAP_WIDTH || newY < 0 || newY >= MAP_HEIGHT) return;
    if (game.map[newY][newX] == WALL) return;

    game.map[game.playerY][game.playerX] = EMPTY; // Clear old position
    game.playerX = newX;
    game.playerY = newY;
    game.map[game.playerY][game.playerX] = PLAYER; // Set new position
}

void* game_loop(void* args) {
    char command;
    while (1) {
        print_map();
        printf("Enter direction (WASD) or Q to quit: ");
        scanf(" %c", &command);
        
        if (command == 'q' || command == 'Q') break;
        switch (command) {
            case 'w': move_player(0, -1); break; // up
            case 's': move_player(0, 1); break;  // down
            case 'a': move_player(-1, 0); break; // left
            case 'd': move_player(1, 0); break;  // right
        }
    }
    return NULL;
}

void* generate_map(void* args) {
    initialize_map();
    spawn_monsters();
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t map_thread, game_thread;

    pthread_create(&map_thread, NULL, generate_map, NULL);
    pthread_join(map_thread, NULL); // Wait for map generation to finish

    pthread_create(&game_thread, NULL, game_loop, NULL);
    pthread_join(game_thread, NULL); // Wait for the game loop to finish

    return 0;
}