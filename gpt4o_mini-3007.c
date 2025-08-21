//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 5

typedef struct {
    int x;
    int y;
} Position;

char grid[GRID_SIZE][GRID_SIZE] = {
    {' ', ' ', ' ', ' ', ' '},
    {' ', 'W', ' ', 'W', ' '},
    {' ', ' ', ' ', ' ', ' '},
    {'W', ' ', 'W', 'W', ' '},
    {' ', ' ', ' ', ' ', 'D'}
};

void print_grid(Position pos) {
    system("clear"); // Clear the console (works on Unix-like systems)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == pos.x && j == pos.y) {
                printf("C "); // C for Character
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int is_valid_move(Position pos) {
    if (pos.x < 0 || pos.x >= GRID_SIZE || pos.y < 0 || pos.y >= GRID_SIZE) {
        return 0;
    }
    if (grid[pos.x][pos.y] == 'W') { // W for Wall
        return 0;
    }
    return 1;
}

int reach_destination(Position pos) {
    if (grid[pos.x][pos.y] == 'D') { // D for Destination
        print_grid(pos);
        printf("You've reached the destination!\n");
        return 1;
    }
    return 0;
}

void move_character(Position pos, int steps) {
    if (steps <= 0 || reach_destination(pos)) {
        return;
    }

    print_grid(pos);
    printf("Move the character: (w: up, s: down, a: left, d: right, x: exit)\n");

    char move;
    scanf(" %c", &move);

    Position new_pos = pos;

    switch (move) {
        case 'w': new_pos.x--; break; // Move up
        case 's': new_pos.x++; break; // Move down
        case 'a': new_pos.y--; break; // Move left
        case 'd': new_pos.y++; break; // Move right
        case 'x': return; // Exit the game
        default: printf("Invalid move!\n"); break;
    }

    if (is_valid_move(new_pos)) {
        move_character(new_pos, steps - 1);
    } else {
        printf("You can't move there!\n");
        move_character(pos, steps); // retry the same position
    }
}

int main() {
    Position start = {0, 0}; // Start position of the character
    printf("Welcome to the Grid Game!\n");
    printf("Try to reach the destination marked with 'D'.\n");
    
    move_character(start, 20); // Limit to 20 moves
    printf("Game Over!\n");
    return 0;
}