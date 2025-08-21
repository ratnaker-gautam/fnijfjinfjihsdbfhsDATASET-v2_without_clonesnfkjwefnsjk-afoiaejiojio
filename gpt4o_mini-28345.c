//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define NUM_MONSTERS 5
#define MAX_ITEMS 3

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x = 1, player_y = 1;
int monster_x[NUM_MONSTERS], monster_y[NUM_MONSTERS];
char items[MAX_ITEMS] = {'🍎', '🍗', '🗡️'};
int item_x[MAX_ITEMS], item_y[MAX_ITEMS];

void initialize_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT-1 || j == 0 || j == MAP_WIDTH-1) {
                map[i][j] = '#'; // Wall
            } else {
                map[i][j] = '.'; // Floor
            }
        }
    }
}

void place_monsters() {
    srand(time(NULL));
    for (int i = 0; i < NUM_MONSTERS; i++) {
        monster_x[i] = rand() % (MAP_WIDTH - 2) + 1;
        monster_y[i] = rand() % (MAP_HEIGHT - 2) + 1;
        if (map[monster_y[i]][monster_x[i]] == '.') {
            map[monster_y[i]][monster_x[i]] = 'M'; // Monster
        } else {
            i--; // Retry placing monster
        }
    }
}

void place_items() {
    srand(time(NULL) + 1);
    for (int i = 0; i < MAX_ITEMS; i++) {
        item_x[i] = rand() % (MAP_WIDTH - 2) + 1;
        item_y[i] = rand() % (MAP_HEIGHT - 2) + 1;
        if (map[item_y[i]][item_x[i]] == '.') {
            map[item_y[i]][item_x[i]] = items[i]; // Place item
        } else {
            i--; // Retry placing item
        }
    }
}

void display_map() {
    printf("\n");
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == player_y && j == player_x) {
                printf("😊"); // Player
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (new_x >= 0 && new_x < MAP_WIDTH && new_y >= 0 && new_y < MAP_HEIGHT) {
        if (map[new_y][new_x] != '#') {
            // Join the adventure!
            player_x = new_x;
            player_y = new_y;

            // Check for monsters
            for (int i = 0; i < NUM_MONSTERS; i++) {
                if (monster_x[i] == player_x && monster_y[i] == player_y) {
                    printf("⚔️ You encountered a monster! Start fighting...\n");
                    return;
                }
            }

            // Check for items
            for (int i = 0; i < MAX_ITEMS; i++) {
                if (item_x[i] == player_x && item_y[i] == player_y) {
                    printf("🎉 You picked up a %c!\n", items[i]);
                    map[player_y][player_x] = '.'; // Clear the item on map
                    return;
                }
            }
        }
    }
}

int main() {
    printf("🌟 Welcome to the Cheery Roguelike Game! 🌟\n");
    initialize_map();
    place_monsters();
    place_items();

    char command;
    while (1) {
        display_map();
        printf("Enter direction (w/a/s/d) to move or 'q' to quit: ");
        scanf(" %c", &command);
        
        if (command == 'q') {
            printf("🌈 Thanks for playing! 🌈\n");
            break;
        } else if (command == 'w') {
            move_player(0, -1);
        } else if (command == 's') {
            move_player(0, 1);
        } else if (command == 'a') {
            move_player(-1, 0);
        } else if (command == 'd') {
            move_player(1, 0);
        } else {
            printf("🚫 Invalid move! Try again.\n");
        }
    }

    return 0;
}