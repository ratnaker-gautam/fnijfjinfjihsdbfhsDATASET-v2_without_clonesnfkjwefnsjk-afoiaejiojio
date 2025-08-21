//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ENEMIES 5
#define MAX_TREASURES 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int is_alive;
} Enemy;

typedef struct {
    Position pos;
} Treasure;

char dungeon[HEIGHT][WIDTH];
Position player;
Enemy enemies[MAX_ENEMIES];
Treasure treasures[MAX_TREASURES];

void initialize_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '.';
        }
    }

    // Set borders
    for (int x = 0; x < WIDTH; x++) {
        dungeon[0][x] = '#';
        dungeon[HEIGHT - 1][x] = '#';
    }
    for (int y = 0; y < HEIGHT; y++) {
        dungeon[y][0] = '#';
        dungeon[y][WIDTH - 1] = '#';
    }
}

void place_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].pos.x = rand() % (WIDTH - 2) + 1; // Not on borders
        enemies[i].pos.y = rand() % (HEIGHT - 2) + 1;
        enemies[i].is_alive = 1;
        dungeon[enemies[i].pos.y][enemies[i].pos.x] = 'E';
    }
}

void place_treasures() {
    for (int i = 0; i < MAX_TREASURES; i++) {
        treasures[i].pos.x = rand() % (WIDTH - 2) + 1; // Not on borders
        treasures[i].pos.y = rand() % (HEIGHT - 2) + 1;
        dungeon[treasures[i].pos.y][treasures[i].pos.x] = 'T';
    }
}

void print_dungeon() {
    system("clear");
    dungeon[player.y][player.x] = '@'; // Player's position
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", dungeon[y][x]);
        }
        printf("\n");
    }
    dungeon[player.y][player.x] = '.'; // Reset player position
}

void move_player(char direction) {
    int new_x = player.x;
    int new_y = player.y;

    if (direction == 'w') new_y--; // Up
    else if (direction == 's') new_y++; // Down
    else if (direction == 'a') new_x--; // Left
    else if (direction == 'd') new_x++; // Right

    if (new_x < 1 || new_x >= WIDTH - 1 || new_y < 1 || new_y >= HEIGHT - 1) return;

    player.x = new_x;
    player.y = new_y;

    // Check for encounters
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].is_alive && enemies[i].pos.x == player.x && enemies[i].pos.y == player.y) {
            printf("You encountered an enemy! Fight or flee!\n");
            // For simplicity, we assume the player always fights
            enemies[i].is_alive = 0; // Enemy defeated
            dungeon[enemies[i].pos.y][enemies[i].pos.x] = '.'; // Clear enemy from dungeon
        }
    }

    // Check for treasures
    for (int i = 0; i < MAX_TREASURES; i++) {
        if (treasures[i].pos.x == player.x && treasures[i].pos.y == player.y) {
            printf("You found a treasure!\n");
            treasures[i].pos.x = -1; // Mark treasure as collected
            treasures[i].pos.y = -1;
        }
    }
}

int main() {
    srand(time(NULL));
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;

    initialize_dungeon();
    place_enemies();
    place_treasures();

    char input;
    while (1) {
        print_dungeon();
        printf("Move (w/a/s/d) or q to quit: ");
        input = getchar();
        while (getchar() != '\n'); // Clean the input buffer

        if (input == 'q') break;
        move_player(input);
    }

    printf("Thanks for playing!\n");
    return 0;
}