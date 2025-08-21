//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define SIZE 10
#define TREASURE 'T'
#define PLAYER 'P'
#define EMPTY '.'
#define ENEMY 'E'
#define GAME_OVER -1

void initialize_game(char grid[SIZE][SIZE], int *player_x, int *player_y);
void print_grid(char grid[SIZE][SIZE]);
void move_player(char grid[SIZE][SIZE], int *player_x, int *player_y, char direction);
int check_outcome(char grid[SIZE][SIZE], int player_x, int player_y);
void place_treasure(char grid[SIZE][SIZE]);
void place_enemies(char grid[SIZE][SIZE]);

int main() {
    char grid[SIZE][SIZE];
    int player_x, player_y;
    char move;
    int game_status;

    printf("Welcome to Treasure Hunt!\n");
    
    initialize_game(grid, &player_x, &player_y);

    do {
        print_grid(grid);
        printf("Move (WASD): ");
        scanf(" %c", &move);
        
        move_player(grid, &player_x, &player_y, move);
        game_status = check_outcome(grid, player_x, player_y);
        
        if (game_status == GAME_OVER) {
            printf("Game Over! You were caught by an enemy.\n");
        } else if (game_status == 1) {
            printf("Congratulations! You found the treasure!\n");
        }

    } while (game_status == 0);

    return 0;
}

void initialize_game(char grid[SIZE][SIZE], int *player_x, int *player_y) {
    srand(time(0));
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    
    *player_x = SIZE / 2;
    *player_y = SIZE / 2;
    grid[*player_x][*player_y] = PLAYER;

    place_treasure(grid);
    place_enemies(grid);
}

void print_grid(char grid[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void move_player(char grid[SIZE][SIZE], int *player_x, int *player_y, char direction) {
    grid[*player_x][*player_y] = EMPTY; // Clear old position

    if (direction == 'w' && *player_x > 0) {
        (*player_x)--;
    } else if (direction == 's' && *player_x < SIZE - 1) {
        (*player_x)++;
    } else if (direction == 'a' && *player_y > 0) {
        (*player_y)--;
    } else if (direction == 'd' && *player_y < SIZE - 1) {
        (*player_y)++;
    }

    grid[*player_x][*player_y] = PLAYER; // Set new position
}

int check_outcome(char grid[SIZE][SIZE], int player_x, int player_y) {
    if (grid[player_x][player_y] == TREASURE) {
        return 1; // Found treasure
    } else if (grid[player_x][player_y] == ENEMY) {
        return GAME_OVER; // Caught by an enemy
    }
    return 0; // Continue game
}

void place_treasure(char grid[SIZE][SIZE]) {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (grid[x][y] != EMPTY);
    
    grid[x][y] = TREASURE;
}

void place_enemies(char grid[SIZE][SIZE]) {
    for (int i = 0; i < 3; i++) { // place 3 enemies
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] != EMPTY);
        
        grid[x][y] = ENEMY;
    }
}