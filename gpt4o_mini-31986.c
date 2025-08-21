//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_WIDTH 6
#define ROOM_HEIGHT 4

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    bool alive;
} Player;

typedef struct {
    Position position;
} Room;

Player player;
Room rooms[NUM_ROOMS];
char map[MAP_HEIGHT][MAP_WIDTH];

void initialize_player() {
    player.position.x = 1;
    player.position.y = 1;
    player.alive = true;
}

void initialize_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].position.x = rand() % (MAP_WIDTH - ROOM_WIDTH - 1) + 1;
        rooms[i].position.y = rand() % (MAP_HEIGHT - ROOM_HEIGHT - 1) + 1;
    }
}

void create_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '#'; // Wall
        }
    }
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int y = 0; y < ROOM_HEIGHT; y++) {
            for (int x = 0; x < ROOM_WIDTH; x++) {
                map[rooms[i].position.y + y][rooms[i].position.x + x] = '.'; // Floor
            }
        }
    }
}

void render_map() {
    system("clear"); // Clear the terminal
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == player.position.x && y == player.position.y) {
                printf("@"); // Player
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

bool move_player(int dx, int dy) {
    int new_x = player.position.x + dx;
    int new_y = player.position.y + dy;
    if (new_x < 0 || new_x >= MAP_WIDTH || new_y < 0 || new_y >= MAP_HEIGHT) return false;
    if (map[new_y][new_x] == '#') return false; // Can't move through walls
    player.position.x = new_x;
    player.position.y = new_y;
    return true;
}

void player_input() {
    char input;
    printf("Enter movement (w/a/s/d): ");
    scanf(" %c", &input);
    switch (input) {
        case 'w': move_player(0, -1); break;
        case 'a': move_player(-1, 0); break;
        case 's': move_player(0, 1); break;
        case 'd': move_player(1, 0); break;
        default: printf("Invalid input!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initialize_player();
    initialize_rooms();
    create_map();

    while (player.alive) {
        render_map();
        player_input();
    }

    printf("Game Over!\n");
    return 0;
}