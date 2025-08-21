//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURE 'T'
#define TRAP 'X'
#define EMPTY '.'
#define PLAYER 'P'

typedef struct {
    int x, y;
} Player;

void initialize_grid(char grid[SIZE][SIZE], Player *player);
void display_grid(char grid[SIZE][SIZE], Player *player);
void move_player(Player *player, char direction, char grid[SIZE][SIZE]);
int is_within_bounds(int x, int y);
void place_treasure_and_traps(char grid[SIZE][SIZE], int *treasures_found);

int main() {
    char grid[SIZE][SIZE];
    Player player = {0, 0}; 
    char move;
    int treasures_found = 0;

    initialize_grid(grid, &player);
    
    while (1) {
        display_grid(grid, &player);
        printf("Enter move (W/A/S/D to move Up/Left/Down/Right, Q to quit): ");
        scanf(" %c", &move);
        
        if (move == 'Q' || move == 'q') {
            printf("Thanks for playing!\n");
            break;
        }
        
        move_player(&player, move, grid);

        if (grid[player.x][player.y] == TREASURE) {
            treasures_found++;
            printf("You found a treasure! Total treasures found: %d\n", treasures_found);
            place_treasure_and_traps(grid, &treasures_found);
        } else if (grid[player.x][player.y] == TRAP) {
            printf("Oh no! You hit a trap! Game over.\n");
            break;
        }
    }

    return 0;
}

void initialize_grid(char grid[SIZE][SIZE], Player *player) {
    srand(time(0));
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    
    grid[player->x][player->y] = PLAYER;
    place_treasure_and_traps(grid, NULL);
}

void display_grid(char grid[SIZE][SIZE], Player *player) {
    printf("\nGrid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == player->x && j == player->y) 
                printf("%c ", PLAYER);
            else
                printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void move_player(Player *player, char direction, char grid[SIZE][SIZE]) {
    int new_x = player->x;
    int new_y = player->y;

    switch (direction) {
        case 'W': case 'w': new_x--; break; // Move Up
        case 'A': case 'a': new_y--; break; // Move Left
        case 'S': case 's': new_x++; break; // Move Down
        case 'D': case 'd': new_y++; break; // Move Right
        default: printf("Invalid move! Use W/A/S/D to move and Q to quit.\n"); return;
    }

    if (is_within_bounds(new_x, new_y)) {
        player->x = new_x;
        player->y = new_y;
    } else {
        printf("You can't move out of bounds!\n");
    }
}

int is_within_bounds(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void place_treasure_and_traps(char grid[SIZE][SIZE], int *treasures_found) {
    // Reinitialize traps and treasure
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] != PLAYER) {
                grid[i][j] = EMPTY;
            }
        }
    }

    grid[rand() % SIZE][rand() % SIZE] = TREASURE;  // Place a treasure
    for (int i = 0; i < 3; i++) {                    // Place 3 traps
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != EMPTY);
        grid[x][y] = TRAP;
    }
}