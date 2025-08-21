//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 10
#define MAX_TRAPS 10

void initialize_grid(char grid[SIZE][SIZE]);
void display_grid(char grid[SIZE][SIZE]);
bool make_move(char grid[SIZE][SIZE], int *x, int *y, char direction);
bool is_valid_move(int x, int y);
void place_traps(char grid[SIZE][SIZE], int traps[MAX_TRAPS][2]);
void get_random_position(int *x, int *y);

int main() {
    char grid[SIZE][SIZE];
    int traps[MAX_TRAPS][2];
    int x = 0, y = 0; // Player's starting position
    char move;
    int moves_remaining = 15;
    bool found_treasure = false;

    initialize_grid(grid);
    place_traps(grid, traps);

    printf("Welcome to Treasure Hunt!\n");
    printf("You have %d moves to find the treasure. Good luck!\n", moves_remaining);
    printf("Moves: w (up), s (down), a (left), d (right)\n");

    while (moves_remaining > 0 && !found_treasure) {
        display_grid(grid);
        printf("Moves remaining: %d\n", moves_remaining);
        printf("Enter your move: ");
        scanf(" %c", &move);

        if (make_move(grid, &x, &y, move)) {
            moves_remaining--;
            if (grid[x][y] == 'T') {
                found_treasure = true;
                printf("Congratulations! You found the treasure!\n");
            } else if (grid[x][y] == 'X') {
                printf("You hit a trap! Game over!\n");
                break;
            }
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    if (!found_treasure) {
        printf("Game over! You ran out of moves!\n");
    }

    return 0;
}

void initialize_grid(char grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = '.';
        }
    }
    grid[0][0] = 'P'; // Starting position of player
    grid[rand() % SIZE][rand() % SIZE] = 'T'; // Place treasure
}

void display_grid(char grid[SIZE][SIZE]) {
    printf("\nGrid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            putchar(grid[i][j]);
            putchar(' ');
        }
        putchar('\n');
    }
}

bool make_move(char grid[SIZE][SIZE], int *x, int *y, char direction) {
    int new_x = *x;
    int new_y = *y;

    switch (direction) {
        case 'w': new_x--; break; // Move up
        case 's': new_x++; break; // Move down
        case 'a': new_y--; break; // Move left
        case 'd': new_y++; break; // Move right
        default: return false; // Invalid move
    }

    if (is_valid_move(new_x, new_y)) {
        grid[*x][*y] = '.'; // Current cell is empty now
        *x = new_x;
        *y = new_y;
        grid[*x][*y] = 'P'; // Update player position
        return true;
    } else {
        return false;
    }
}

bool is_valid_move(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

void place_traps(char grid[SIZE][SIZE], int traps[MAX_TRAPS][2]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_TRAPS; i++) {
        int trap_x, trap_y;
        do {
            get_random_position(&trap_x, &trap_y);
        } while (grid[trap_x][trap_y] != '.');
        grid[trap_x][trap_y] = 'X'; // Place a trap
        traps[i][0] = trap_x;
        traps[i][1] = trap_y;
    }
}

void get_random_position(int *x, int *y) {
    *x = rand() % SIZE;
    *y = rand() % SIZE;
}