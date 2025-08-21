//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10
#define NUM_MONSTERS 5
#define PLAYER 'P'
#define MONSTER 'M'
#define EMPTY '.'

// Struct for player position
typedef struct {
    int x, y;
} Player;

// Struct for monster position
typedef struct {
    int x, y;
} Monster;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Player player;
Monster monsters[NUM_MONSTERS];

// Function to initialize the dungeon
void init_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = EMPTY;
        }
    }
    player.x = DUNGEON_WIDTH / 2;
    player.y = DUNGEON_HEIGHT / 2;
    dungeon[player.y][player.x] = PLAYER;
}

// Function to randomly place monsters in the dungeon
void place_monsters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_WIDTH;
            y = rand() % DUNGEON_HEIGHT;
        } while (dungeon[y][x] != EMPTY); // Ensure monster doesn't overlap a player or other monster
        monsters[i].x = x;
        monsters[i].y = y;
        dungeon[y][x] = MONSTER;
    }
}

// Function to draw the dungeon
void draw_dungeon() {
    printf("\n");
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

// Function to handle player movement
void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;

    // Check for boundaries
    if (new_x >= 0 && new_x < DUNGEON_WIDTH && new_y >= 0 && new_y < DUNGEON_HEIGHT) {
        // Check if the cell is empty or contains a monster
        if (dungeon[new_y][new_x] == EMPTY) {
            dungeon[player.y][player.x] = EMPTY; // Clear old position
            player.x = new_x;
            player.y = new_y;
            dungeon[player.y][player.x] = PLAYER; // Set new position
        } else if (dungeon[new_y][new_x] == MONSTER) {
            printf("You encountered a monster!\n");
            // For simplicity, just remove the monster after encountering
            dungeon[new_y][new_x] = EMPTY; // Monster defeated
        }
    }
}

// Main game loop
void game_loop() {
    char input;
    while (1) {
        draw_dungeon();
        printf("Use WASD to move (W=up, A=left, S=down, D=right) or Q to quit:\n");
        input = getchar();
        getchar(); // To consume the newline

        if (input == 'q' || input == 'Q') {
            break;
        } else if (input == 'w' || input == 'W') {
            move_player(0, -1);
        } else if (input == 's' || input == 'S') {
            move_player(0, 1);
        } else if (input == 'a' || input == 'A') {
            move_player(-1, 0);
        } else if (input == 'd' || input == 'D') {
            move_player(1, 0);
        } else {
            printf("Invalid command.\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    init_dungeon();
    place_monsters();
    game_loop();
    printf("Game over!\n");
    return 0;
}