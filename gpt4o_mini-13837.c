//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define ROOM_SIZE 10
#define DUNGEON_SIZE 15

char dungeon[DUNGEON_SIZE][DUNGEON_SIZE];

typedef struct {
    int x, y;
} Player;

void initialize_dungeon() {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            dungeon[i][j] = '#'; // walls
        }
    }
}

void generate_room(int x, int y) {
    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            dungeon[x + i][y + j] = '.'; // floor
        }
    }
}

void create_dungeon() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        int x = rand() % (DUNGEON_SIZE - ROOM_SIZE);
        int y = rand() % (DUNGEON_SIZE - ROOM_SIZE);
        generate_room(x, y);
    }
}

void display_dungeon(Player player) {
    system("clear"); // Clear terminal, might use "cls" for Windows environments
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf("@"); // Player
            } else {
                printf("%c", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(Player *player, char direction) {
    int new_x = player->x;
    int new_y = player->y;

    if (direction == 'w' && player->x > 0) new_x--; // Up
    if (direction == 's' && player->x < DUNGEON_SIZE - 1) new_x++; // Down
    if (direction == 'a' && player->y > 0) new_y--; // Left
    if (direction == 'd' && player->y < DUNGEON_SIZE - 1) new_y++; // Right

    // Check if the new position is walkable
    if (dungeon[new_x][new_y] == '.') {
        player->x = new_x;
        player->y = new_y;
    }
}

int main() {
    Player player = {1, 1}; // Starting position
    initialize_dungeon();
    create_dungeon();

    char move;
    while (1) {
        display_dungeon(player);
        printf("Move (w/a/s/d): ");
        scanf(" %c", &move);
        move_player(&player, move);
    }

    return 0;
}