//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'
#define COFFEE 'C'
#define PHONE 'O'
#define BOSS 'B'
#define EXIT 'E'

char grid[SIZE][SIZE];
int player_x, player_y;

void initialize_grid() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 0 || j == 0 || i == SIZE - 1 || j == SIZE - 1) {
                grid[i][j] = WALL;
            } else {
                int rand_choice = rand() % 5;
                if (rand_choice == 0) {
                    grid[i][j] = COFFEE;
                } else if (rand_choice == 1) {
                    grid[i][j] = PHONE;
                } else if (rand_choice == 2) {
                    grid[i][j] = BOSS;
                } else if (rand_choice == 3) {
                    grid[i][j] = EXIT;
                } else {
                    grid[i][j] = EMPTY;
                }
            }
        }
    }
    player_x = 1;
    player_y = 1;
    grid[player_x][player_y] = PLAYER;
}

void display_grid() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void move_player(int new_x, int new_y) {
    // Check for wall collision
    if (grid[new_x][new_y] == WALL) {
        printf("Ouch! You ran into a wall. Not a great start!\n");
        return;
    }

    // Check for distractions
    if (grid[new_x][new_y] == PHONE) {
        printf("You got distracted by the ringing phone! Darn it!\n");
    } else if (grid[new_x][new_y] == BOSS) {
        printf("Oh no! Your boss spotted you! Back to work!\n");
        new_x = player_x;
        new_y = player_y;
    } else if (grid[new_x][new_y] == COFFEE) {
        printf("Aha! You found a coffee! You feel energized!\n");
    } else if (grid[new_x][new_y] == EXIT) {
        printf("You found the exit! Freedom is near!\n");
        exit(0);
    }

    // Move the player
    grid[player_x][player_y] = EMPTY;
    player_x = new_x;
    player_y = new_y;
    grid[player_x][player_y] = PLAYER;
}

int main() {
    char command;
    initialize_grid();
    
    printf("Welcome to 'Escape the Boring Meeting'!\n");
    printf("Your goal is to escape from dull meetings.\n");
    printf("Commands: 'w' (up), 's' (down), 'a' (left), 'd' (right)\n");
    printf("Find the exit (E) while avoiding your boss (B)!\n\n");
    
    while (1) {
        display_grid();
        
        printf("Enter your move: ");
        scanf(" %c", &command);
        
        switch (command) {
            case 'w':
                move_player(player_x - 1, player_y);
                break;
            case 's':
                move_player(player_x + 1, player_y);
                break;
            case 'a':
                move_player(player_x, player_y - 1);
                break;
            case 'd':
                move_player(player_x, player_y + 1);
                break;
            default:
                printf("That's not a valid command! Try again!\n");
        }
    }
    
    return 0;
}