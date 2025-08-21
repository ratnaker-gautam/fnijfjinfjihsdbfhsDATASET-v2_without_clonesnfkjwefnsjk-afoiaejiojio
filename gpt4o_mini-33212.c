//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_HEIGHT 10
#define DUNGEON_WIDTH 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
int player_x, player_y;

void initialize_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            if (rand() % 5 == 0) {
                dungeon[i][j] = WALL; // 20% chance of a wall
            } else {
                dungeon[i][j] = EMPTY;
            }
        }
    }

    // Place the player at a random position in the dungeon
    player_x = rand() % DUNGEON_HEIGHT;
    player_y = rand() % DUNGEON_WIDTH;
    dungeon[player_x][player_y] = PLAYER;
}

void display_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (new_x >= 0 && new_x < DUNGEON_HEIGHT && new_y >= 0 && new_y < DUNGEON_WIDTH) {
        if (dungeon[new_x][new_y] == EMPTY) {
            dungeon[player_x][player_y] = EMPTY; // Leave the old position
            player_x = new_x; // Update player position
            player_y = new_y;
            dungeon[player_x][player_y] = PLAYER; // Mark new player position
        } else {
            printf("Cannot move into a wall!\n");
        }
    } else {
        printf("Cannot move outside the dungeon boundary!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_dungeon();
    char command;

    while (1) {
        display_dungeon();
        printf("Move (WASD) or Q to quit: ");
        command = getchar();
        getchar(); // Consume newline character

        switch (command) {
            case 'w':
            case 'W':
                move_player(-1, 0);
                break;
            case 'a':
            case 'A':
                move_player(0, -1);
                break;
            case 's':
            case 'S':
                move_player(1, 0);
                break;
            case 'd':
            case 'D':
                move_player(0, 1);
                break;
            case 'q':
            case 'Q':
                printf("Exiting game.\n");
                return 0;
            default:
                printf("Invalid command! Use WASD to move, Q to quit.\n");
        }
    }

    return 0;
}