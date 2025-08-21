//GPT-4o-mini DATASET v1.0 Category: Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define GRID_SIZE 5
#define MAX_PLAYERS 4
#define TREASURE_COUNT 3

char grid[GRID_SIZE][GRID_SIZE];
int treasure_positions[TREASURE_COUNT][2];
char *players[MAX_PLAYERS];
int player_count = 0;

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void place_treasures() {
    srand(time(NULL));
    for (int i = 0; i < TREASURE_COUNT; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] == 'T'); // Ensure no duplicate treasure
        grid[x][y] = 'T';
        treasure_positions[i][0] = x;
        treasure_positions[i][1] = y;
    }
}

void print_grid() {
    printf("Current Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void add_player(const char *player_name) {
    if (player_count < MAX_PLAYERS) {
        players[player_count++] = strdup(player_name);
        printf("%s joined the game!\n", player_name);
    } else {
        printf("Player limit reached!\n");
    }
}

int check_treasure(int x, int y) {
    for (int i = 0; i < TREASURE_COUNT; i++) {
        if (treasure_positions[i][0] == x && treasure_positions[i][1] == y) {
            return 1; // Treasure found
        }
    }
    return 0; // No treasure found
}

void player_turn(const char *player_name) {
    int x, y;
    printf("%s's turn! Enter coordinates (row and column): ", player_name);
    scanf("%d %d", &x, &y);

    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        printf("Invalid coordinates! Try again.\n");
        return;
    }

    if (check_treasure(x, y)) {
        printf("Congratulations, %s! You found a treasure at (%d, %d)!\n", player_name, x, y);
        grid[x][y] = 'F'; // Mark treasure as found
    } else {
        printf("No treasure at (%d, %d). Better luck next time!\n", x, y);
    }
}

int main() {
    char player_name[30];

    initialize_grid();
    place_treasures();

    printf("Welcome to the Treasure Hunt Game!\n");
    printf("Enter player names (type 'done' to finish):\n");

    while (1) {
        printf("Player %d: ", player_count + 1);
        scanf("%s", player_name);
        if (strcmp(player_name, "done") == 0) {
            break;
        }
        add_player(player_name);
    }

    while (1) {
        for (int i = 0; i < player_count; i++) {
            print_grid();
            player_turn(players[i]);
        }

        // Check if all treasures are found
        int treasures_remaining = 0;
        for (int i = 0; i < TREASURE_COUNT; i++) {
            if (grid[treasure_positions[i][0]][treasure_positions[i][1]] == 'T') {
                treasures_remaining++;
            }
        }

        if (treasures_remaining == 0) {
            printf("All treasures have been found! Game over!\n");
            break;
        }
    }

    // Clean up player memory
    for (int i = 0; i < player_count; i++) {
        free(players[i]);
    }

    return 0;
}