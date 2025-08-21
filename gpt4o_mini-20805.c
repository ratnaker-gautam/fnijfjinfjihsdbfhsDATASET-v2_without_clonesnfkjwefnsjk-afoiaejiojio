//GPT-4o-mini DATASET v1.0 Category: Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define EMPTY ' '
#define PLAYER 'P'
#define TREASURE 'T'
#define WALL 'W'

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE], int *player_x, int *player_y);
void display_grid(char grid[GRID_SIZE][GRID_SIZE]);
void move_player(char grid[GRID_SIZE][GRID_SIZE], int *player_x, int *player_y, char move);
int check_for_treasure(char grid[GRID_SIZE][GRID_SIZE], int player_x, int player_y);
int is_valid_move(int x, int y);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    int player_x, player_y;
    char move;
    int found_treasure = 0;

    srand(time(0));  // Seed random number generator
    initialize_grid(grid, &player_x, &player_y);

    printf("Welcome to the Treasure Hunt Game!\n");
    printf("You are represented by 'P' on the grid. Find the 'T' to win.\n");
    printf("Enter 'w' to move up, 's' to move down, 'a' to move left, 'd' to move right, or 'q' to quit.\n");

    while (!found_treasure) {
        display_grid(grid);
        printf("Your move: ");
        move = getchar();
        getchar();  // To consume the newline character

        if (move == 'q') {
            printf("Thanks for playing!\n");
            break;
        }

        move_player(grid, &player_x, &player_y, move);
        found_treasure = check_for_treasure(grid, player_x, player_y);
    }

    if (found_treasure) {
        printf("Congratulations! You found the treasure!\n");
    }

    return 0;
}

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE], int *player_x, int *player_y) {
    // Place walls randomly on the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 5 == 0) {
                grid[i][j] = WALL;  // 20% chance to place a wall
            } else {
                grid[i][j] = EMPTY;
            }
        }
    }

    // Randomly place the player and treasure
    *player_x = rand() % GRID_SIZE;
    *player_y = rand() % GRID_SIZE;
    grid[*player_x][*player_y] = PLAYER;

    int treasure_x, treasure_y;
    do {
        treasure_x = rand() % GRID_SIZE;
        treasure_y = rand() % GRID_SIZE;
    } while (grid[treasure_x][treasure_y] != EMPTY);  // Ensure treasure is not on a wall
    grid[treasure_x][treasure_y] = TREASURE;
}

void display_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\nGrid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void move_player(char grid[GRID_SIZE][GRID_SIZE], int *player_x, int *player_y, char move) {
    int new_x = *player_x;
    int new_y = *player_y;

    switch (move) {
        case 'w': new_x--; break; // Move up
        case 's': new_x++; break; // Move down
        case 'a': new_y--; break; // Move left
        case 'd': new_y++; break; // Move right
        default: printf("Invalid move! Try again.\n"); return;
    }

    if (is_valid_move(new_x, new_y)) {
        grid[*player_x][*player_y] = EMPTY;  // Clear old position
        *player_x = new_x;
        *player_y = new_y;
        grid[*player_x][*player_y] = PLAYER;  // Set new position
    } else {
        printf("You hit a wall! Try a different direction.\n");
    }
}

int is_valid_move(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

int check_for_treasure(char grid[GRID_SIZE][GRID_SIZE], int player_x, int player_y) {
    return grid[player_x][player_y] == TREASURE;
}