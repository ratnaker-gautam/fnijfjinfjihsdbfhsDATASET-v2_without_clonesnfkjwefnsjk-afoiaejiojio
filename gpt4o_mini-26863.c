//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAZE_SIZE 10
#define NUM_SHADOWS 3

char maze[MAZE_SIZE][MAZE_SIZE];
int player_x, player_y;
int shadows[NUM_SHADOWS][2]; // To store shadow positions
int hidden_item_x, hidden_item_y;

void initialize_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = '.';
        }
    }
    maze[player_x][player_y] = 'P'; // Starting point
    // Place shadows randomly
    for (int i = 0; i < NUM_SHADOWS; i++) {
        shadows[i][0] = rand() % MAZE_SIZE;
        shadows[i][1] = rand() % MAZE_SIZE;
        while (maze[shadows[i][0]][shadows[i][1]] != '.') {
            shadows[i][0] = rand() % MAZE_SIZE;
            shadows[i][1] = rand() % MAZE_SIZE;
        }
        maze[shadows[i][0]][shadows[i][1]] = 'S';
    }
    // Place a hidden item
    hidden_item_x = rand() % MAZE_SIZE;
    hidden_item_y = rand() % MAZE_SIZE;
    while (maze[hidden_item_x][hidden_item_y] != '.') {
        hidden_item_x = rand() % MAZE_SIZE;
        hidden_item_y = rand() % MAZE_SIZE;
    }
    maze[hidden_item_x][hidden_item_y] = 'H'; // Hidden item
}

void print_maze() {
    printf("\n");
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void move_shadows() {
    for (int i = 0; i < NUM_SHADOWS; i++) {
        int direction = rand() % 4; // Randomly move up, down, left or right
        int new_x = shadows[i][0];
        int new_y = shadows[i][1];

        switch(direction) {
            case 0: new_x--; break; // Move up
            case 1: new_x++; break; // Move down
            case 2: new_y--; break; // Move left
            case 3: new_y++; break; // Move right
        }

        // Make sure shadows stay within bounds
        if (new_x >= 0 && new_x < MAZE_SIZE && new_y >= 0 && new_y < MAZE_SIZE) {
            maze[shadows[i][0]][shadows[i][1]] = '.'; // Clear old position
            shadows[i][0] = new_x;
            shadows[i][1] = new_y;
            maze[new_x][new_y] = 'S'; // Mark new position
        }
    }
}

int main() {
    srand(time(NULL));
    player_x = 0;
    player_y = 0; // Starting position

    initialize_maze();
    char input;

    while (1) {
        print_maze();
        printf("You're being watched! Where will you go? (W/A/S/D): ");
        scanf(" %c", &input);

        // Check for player move
        if (input == 'w' && player_x > 0) player_x--; // Move up
        else if (input == 's' && player_x < MAZE_SIZE - 1) player_x++; // Move down
        else if (input == 'a' && player_y > 0) player_y--; // Move left
        else if (input == 'd' && player_y < MAZE_SIZE - 1) player_y++; // Move right
        else {
            printf("Invalid move. You feel the presence watching you closely...\n");
            continue;
        }

        // Move player
        maze[player_x][player_y] = 'P';

        // Check if the player encounters a shadow
        for (int i = 0; i < NUM_SHADOWS; i++) {
            if (player_x == shadows[i][0] && player_y == shadows[i][1]) {
                printf("A shadow has caught you! Game Over.\n");
                return 0;
            }
        }

        // Check if player finds the hidden item
        if (player_x == hidden_item_x && player_y == hidden_item_y) {
            printf("You found the hidden item! You've won!\n");
            return 0;
        }

        // Move shadows after player input
        move_shadows();
    }

    return 0;
}