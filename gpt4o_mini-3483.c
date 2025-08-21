//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_MONSTERS 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Monster;

char dungeon[HEIGHT][WIDTH];
Player player;
Monster monsters[MAX_MONSTERS];

void initialize();
void generate_dungeon();
void place_player();
void place_monsters();
void draw_dungeon();
void move_player(char direction);
int is_move_valid(int new_x, int new_y);
void game_loop();

int main() {
    srand(time(NULL));
    initialize();
    generate_dungeon();
    place_player();
    place_monsters();
    game_loop();
    return 0;
}

void initialize() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = '#'; // Initialize everything to walls
        }
    }
}

void generate_dungeon() {
    for (int x = 1; x < WIDTH - 1; x++) {
        for (int y = 1; y < HEIGHT - 1; y++) {
            dungeon[y][x] = (rand() % 4) ? ' ' : '#'; // Randomly place walls and floors
        }
    }
}

void place_player() {
    player.x = 1;
    player.y = 1;
    dungeon[player.y][player.x] = 'P'; // Place player
}

void place_monsters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        monsters[i].x = rand() % (WIDTH - 2) + 1;
        monsters[i].y = rand() % (HEIGHT - 2) + 1;
        
        // Ensure monsters do not overlap with player
        if (monsters[i].x == player.x && monsters[i].y == player.y) {
            monsters[i].x = (monsters[i].x + 1) % (WIDTH - 2) + 1;
            monsters[i].y = (monsters[i].y + 1) % (HEIGHT - 2) + 1;
        }
        dungeon[monsters[i].y][monsters[i].x] = 'M'; // Place monster
    }
}

void draw_dungeon() {
    system("clear"); // For Linux
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

void move_player(char direction) {
    dungeon[player.y][player.x] = ' '; // Clear current position
    int new_x = player.x;
    int new_y = player.y;

    switch (direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
    }

    if (is_move_valid(new_x, new_y)) {
        player.x = new_x;
        player.y = new_y;
    }
    dungeon[player.y][player.x] = 'P'; // Place player in new position
}

int is_move_valid(int new_x, int new_y) {
    return dungeon[new_y][new_x] != '#'; // Check if new position is not a wall
}

void game_loop() {
    char command;
    while (1) {
        draw_dungeon();
        printf("Use WASD to move. Press 'q' to quit.\n");
        command = getchar();
        getchar(); // To consume the newline character

        if (command == 'q') {
            break; // Exit game
        }
        move_player(command);
    }
}