//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5

char dungeon[MAP_HEIGHT][MAP_WIDTH];
int player_x = 1, player_y = 1;
bool running = true;

typedef struct {
    int x;
    int y;
} Monster;

Monster monsters[NUM_MONSTERS];

void initialize_dungeon() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }

    dungeon[player_y][player_x] = '@';  // Player's starting position

    // Place walls
    for (int i = 0; i < MAP_HEIGHT; i++) {
        dungeon[i][0] = dungeon[i][MAP_WIDTH - 1] = '#'; // Left and right walls
    }
    for (int j = 0; j < MAP_WIDTH; j++) {
        dungeon[0][j] = dungeon[MAP_HEIGHT - 1][j] = '#';  // Top and bottom walls
    }
}

void draw_dungeon() {
    system("clear");  // Clear the terminal
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

void place_monsters() {
    srand(time(NULL));
    for (int i = 0; i < NUM_MONSTERS; i++) {
        int x, y;
        do {
            x = rand() % (MAP_WIDTH - 2) + 1;
            y = rand() % (MAP_HEIGHT - 2) + 1;
        } while (dungeon[y][x] != '.');

        monsters[i].x = x;
        monsters[i].y = y;
        dungeon[y][x] = 'M';  // Place monster
    }
}

void* monster_movement(void* arg) {
    while (running) {
        for (int i = 0; i < NUM_MONSTERS; i++) {
            if (monsters[i].x != 0 && monsters[i].y != 0) {
                int move_x = (rand() % 3) - 1;  // Move -1, 0, or 1
                int move_y = (rand() % 3) - 1;  // Move -1, 0, or 1

                int new_x = monsters[i].x + move_x;
                int new_y = monsters[i].y + move_y;

                if (new_x > 0 && new_x < MAP_WIDTH - 1 && new_y > 0 && new_y < MAP_HEIGHT - 1 && 
                    dungeon[new_y][new_x] == '.') {
                    // Move monster to new position
                    dungeon[monsters[i].y][monsters[i].x] = '.'; // Clear old position
                    monsters[i].x = new_x;
                    monsters[i].y = new_y;
                    dungeon[new_y][new_x] = 'M';  // Place monster at new position
                }
            }
        }
        sleep(1);  // Wait for a second before the next move
    }
    return NULL;
}

void handle_input() {
    char input;
    while (running) {
        input = getchar();
        int new_x = player_x, new_y = player_y;

        switch (input) {
            case 'w': new_y--; break; // Up
            case 's': new_y++; break; // Down
            case 'a': new_x--; break; // Left
            case 'd': new_x++; break; // Right
            case 'q': running = false; break; // Quit
        }

        if (dungeon[new_y][new_x] == '.') {  // If the new position is free
            dungeon[player_y][player_x] = '.';  // Clear old position
            player_x = new_x;
            player_y = new_y;
            dungeon[player_y][player_x] = '@';  // Update player position
        }

        draw_dungeon();  // Redraw the dungeon after movement
    }
}

int main() {
    initialize_dungeon();
    place_monsters();
    draw_dungeon();

    pthread_t monster_thread;
    pthread_create(&monster_thread, NULL, monster_movement, NULL);
    
    handle_input();

    running = false;  // Stop monster movement
    pthread_join(monster_thread, NULL);  // Wait for the monster thread to finish

    printf("Game Over!\n");
    return 0;
}