//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10
#define PLAYER 'P'
#define MONSTER 'M'
#define EMPTY '.'

char dungeon[HEIGHT][WIDTH];
int player_x = 0;
int player_y = 0;

void initialize_dungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = EMPTY;
        }
    }
}

void place_monsters(int count) {
    for (int i = 0; i < count; i++) {
        int mx, my;
        do {
            mx = rand() % WIDTH;
            my = rand() % HEIGHT;
        } while (dungeon[my][mx] != EMPTY);
        dungeon[my][mx] = MONSTER;
    }
}

void print_dungeon() {
    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player_y && j == player_x) {
                printf("%c ", PLAYER);
            } else {
                printf("%c ", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(char direction) {
    int new_x = player_x;
    int new_y = player_y;
    
    switch (direction) {
        case 'w': new_y--; break; // Move up
        case 's': new_y++; break; // Move down
        case 'a': new_x--; break; // Move left
        case 'd': new_x++; break; // Move right
        default: return; // Invalid move
    }

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        player_x = new_x;
        player_y = new_y;

        // Check for monster encounter
        if (dungeon[player_y][player_x] == MONSTER) {
            printf("You encountered a monster! Game Over.\n");
            exit(0);
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    place_monsters(5);
    
    char command;
    while (1) {
        print_dungeon();
        printf("Move (w/a/s/d): ");
        command = getchar();
        getchar(); // To consume the newline character
        move_player(command);
    }
    
    return 0;
}